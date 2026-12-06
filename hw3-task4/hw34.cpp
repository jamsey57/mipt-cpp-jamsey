// Класс-функтор IsCourse хранит курс и выступает в роли фильтра.
// Лямбда-функция без захвата [](const Request& a, const Request& b) в сортировке по приоритету.
// Лямбда-функция с захватом в filter(req, [k](const Request& r) для фильтрации
// std::function в void filter(std::vector<Request>& req, std::function<bool(const Request&)> f) -
// туда передавалась как лямбда, так и функтор в filter_course и filter_priority.
// filter_priority - своя команда, оставляющая только заявки с приоритетом >= k.
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <functional>
class Request {
public:
    Request(int id, int course, int priority) : id_(id), course_(course), priority_(priority) {}
    friend std::ostream& operator<<(std::ostream& out, const Request& x) {
        return out << x.id_ << ":" << x.course_ << ":" << x.priority_;
    }
    int course() const {
        return course_;
    }
    int priority() const {
        return priority_;
    }
private:
    int id_;
    int course_;
    int priority_;
};
class IsCourse {
public:
    int course_;
    IsCourse(int course) : course_(course) {}
    bool operator() (const Request& r) const {
        return r.course() == course_;
    }
};
void filter(std::vector<Request>& req, std::function<bool(const Request&)> f) {
    std::vector<Request> res;
    for (const auto& r : req) {
        if (f(r)) {
            res.push_back(r);
        }
    }
    req = std::move(res);
}
int main() {
    std::string line;
    std::vector<Request> req;
    while (std::getline(std::cin, line)) {
        std::istringstream ss(line);
        std::string c;
        if (!(ss >> c)) {
            continue;
        }
        if (c == "quit") {
            break;
        } else if (c == "add") {
            int id, course, priority;
            if (!(ss >> id >> course >> priority)) {
                std::cout << "error\n";
                continue;
            }
            Request rq = {id, course, priority};
            req.push_back(rq);
        } else if (c == "print") {
            if (req.size() == 0) {
                std::cout << "(empty)\n";
            } else {
                for (auto& r : req) {
                    std::cout << r << " ";
                }
                std::cout << "\n";
            }
        } else if (c == "filter_course") {
            int crs;
            if (!(ss >> crs)) {
                std::cout << "error\n";
                continue;
            }
            filter(req, IsCourse(crs));
        } else if (c == "sort_priority") {
            std::sort(req.begin(), req.end(), [](const Request& a, const Request& b) {
                return a.priority() > b.priority();
            });
        } else if (c == "filter_priority") {
            int k;
            if (!(ss >> k)) {
                std::cout << "error\n";
                continue;
            }
            filter(req, [k](const Request& r) {
                return r.priority() >= k;
            });
        } else {
            std::cout << "error\n";
        }
    }
    return 0;
}