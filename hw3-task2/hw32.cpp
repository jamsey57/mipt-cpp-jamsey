// Concept: Ok = Comparable<T> && Printable<T>.
// Comparable: для двух значений T определено a == b, результат bool.
// Printable: для T определён out << a, результат std::ostream&.
// Оба параметра шаблона Pair<T1, T2> должны удовлетворять Ok.
// Примеры типов, для которых Pair не компилируется: struct - нет ни вывода, ни сравнимости, vector - нет вывода.
// Своё дополнение: шаблонная функция swapper(const Pair<T1, T2>&) -> Pair<T2, T1>
// меняет first и second местами. Команды swap room i / swap course i печатают переставленные
// аргументы i-го элемента соотв. журнала.
#include <iostream>
#include <string>
#include <vector>
#include <concepts>
#include <sstream>
#include <exception>
class ParseError : public std::exception {
public:
  ParseError(std::string message) : message_(message) {}
  const char* what() const noexcept {return message_.c_str();}
private:
  std::string message_;
};

template <typename T>
concept Comparable = requires(T a, T b) {{ a == b } -> std::same_as<bool>;};
template <typename T>
concept Printable = requires(std::ostream& out, T a) {{ out << a } -> std::same_as<std::ostream&>;};
template <typename T>
concept Ok = Comparable<T> && Printable<T>;

template <Ok T1, Ok T2>
class Pair {
public:
  T1 first;
  T2 second;
  Pair(T1 a, T2 b) : first(a), second(b) {}
  bool operator==(const Pair& x) const {
    return (first == x.first) && (second == x.second);
  }
  friend std::ostream& operator<<(std::ostream& out, const Pair& x) {
  return out << "(" << x.first << ", " << x.second << ")";
  }
};

template <Ok T1, Ok T2>
Pair<T2, T1> swapper(const Pair<T1, T2>& p) {
  return Pair<T2, T1>(p.second, p.first);
}

int main() {
  std::string c;
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
  while (std::getline(std::cin, c)) {
    try {
        std::istringstream ss(c);
        std::string line;
        if (!(ss >> line)) {
            continue;
        }
        if (line == "quit") {
            break;
        } else if (line == "put") {
            std::string journal;
            if (!(ss >> journal)) {
                throw ParseError("wrong arguments");
            }
            if (journal == "room") {
                std::string name;
                int aud;
                if (!(ss >> name >> aud)) {
                    throw ParseError("wrong arguments");
                }
                Pair p = {name, aud};
                room.push_back(p);
            } else if (journal == "course") {
                int slot;
                std::string title;
                if (!(ss >> slot >> title)) {
                    throw ParseError("wrong arguments");
                }
                Pair p = {slot, title};
                course.push_back(p);
            } else {
                throw ParseError("unknown journal");
            }
        } else if (line == "print") {
            std::string journal;
            if (!(ss >> journal)) {
                throw ParseError("wrong arguments");
            }
            if (journal == "room") {
                for (const auto& ro : room) {
                    std::cout << ro << " ";
                }
                std::cout << "\n";
            } else if (journal == "course") {
                for (const auto& co : course) {
                    std::cout << co << " ";
                }
                std::cout << "\n";
            } else {
                throw ParseError("unknown journal");
            }
        } else if (line == "eq") {
            std::string journal;
            if (!(ss >> journal)) {
                throw ParseError("wrong arguments");
            }
            if (journal == "room") {
                int i, j;
                if (!(ss >> i >> j)) {
                    throw ParseError("wrong arguments");
                }
                if (i < 0 || i >= room.size() || j < 0 || j >= room.size()) {
                    throw ParseError("impossible indices");
                }
                if (room[i] == room[j]) {
                    std::cout << "equal\n";
                } else {
                    std::cout << "not equal\n";
                }
            } else if (journal == "course") {
                int i, j;
                if (!(ss >> i >> j)) {
                    throw ParseError("wrong arguments");
                }
                if (i < 0 || i >= course.size() || j < 0 || j >= course.size()) {
                    throw ParseError("impossible indices");
                }
                if (course[i] == course[j]) {
                    std::cout << "equal\n";
                } else {
                    std::cout << "not equal\n";
                }
            } else {
                throw ParseError("unknown journal");
            }
        } else if (line == "find") {
            std::string journal;
            std::string name;
            if (!(ss >> journal >> name)) {
                throw ParseError("missing arguments");
            }
            if (journal != "room") {
                throw ParseError("unknown journal");
            }
            bool found = false;
            for (const auto& p : room) {
                if (p.first == name) {
                    std::cout << p << "\n";
                    found = true;
                    break;
                }
            }
            if (!found) {
                throw ParseError("not found");
            }
        } else if (line == "swap") {
            std::string journal;
            if (!(ss >> journal)) {
                throw ParseError("wrong arguments");
            }
            if (journal == "room") {
                int i;
                if (!(ss >> i)) {
                    throw ParseError("wrong arguments");
                }
                if (i < 0 || i >= room.size()) {
                    throw ParseError("impossible indices");
                }
                std::cout << swapper(room[i]) << "\n";
            } else if (journal == "course") {
                int i;
                if (!(ss >> i)) {
                    throw ParseError("wrong arguments");
                }
                if (i < 0 || i >= course.size()) {
                    throw ParseError("impossible indices");
                }
                std::cout << swapper(course[i]) << "\n";
            } else {
                throw ParseError("unknown journal");
            }
        } else {
            throw ParseError("unknown command");
        }
    } catch(const ParseError& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
  return 0;
}
