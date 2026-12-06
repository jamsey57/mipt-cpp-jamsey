// Своя команда - mean. Она ищет средний балл по всем сданным работам. Если в момент ее вызова журнал пуст,
// бросает StateError
// Пример ввода и вывода для команды:
// Ввод
// add 1 8
// add 5 5
// mean
// undo
// undo
// mean
// Вывод
// mean score is: 6.50
// error: this journal is empty

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <exception>
#include <sstream>
class LabError : public std::exception {
public:
  LabError(std::string message) : message_(message) {}
  const char* what() const noexcept {return message_.c_str();}
private:
  std::string message_;
};
class ParseError : public LabError {
public:
  ParseError(std::string message) : LabError(message) {}
};
class RangeError : public LabError {
public:
  RangeError() : LabError("score out of range") {}
};
class StateError : public LabError {
public:
  StateError(std::string message) : LabError(message) {}
};

struct Entry {
  int id;
  int score;
};

std::ostream& operator<<(std::ostream& out, const Entry& entry) {
  return out << entry.id << ":" << entry.score;
}
class Registry {
public:
  void add(const Entry& log) {
    if (log.score < 0 || log.score > 10) {
      throw RangeError();
    }
    logs_.push_back(log);
  }
  void list() {
    if (logs_.size() == 0) {
      std::cout << "(empty)\n";
    } else {
      for (auto log : logs_) {
        std::cout << log << " ";
      }
      std::cout << "\n";
    }
  }
  void undo() {
    if (logs_.size() == 0) {
      throw StateError("nothing to undo");
    }
    logs_.pop_back();
  }
  void mean() {
    if (logs_.size() == 0) {
      throw StateError("this journal is empty");
    }
    int m = 0;
    for (auto x : logs_) {
      m += x.score;
    }
    double ans = m * 1.0 / (logs_.size());
    std::cout << std::fixed << std::setprecision(2) << "mean score is: " << ans << "\n";
  }
private:
  std::vector<Entry> logs_;
};

int main() {
  std::string c;
  Registry reg;
  while (std::getline(std::cin, c)) {
    try {
      std::istringstream ss(c);
      std::string line;
      if (!(ss >> line)) {
        continue;
      }
      if (line == "stop") {
        std::string smth;
        if (ss >> smth) {
          throw ParseError("unknown argument");
        }
        break;
      } else if (line == "add") {
        int id;
        int score;
        std::string smth;
        if (!(ss >> id >> score) || ss >> smth) {
          throw ParseError("invalid arguments");
        }
        reg.add({id, score});
      } else if (line == "list") {
        std::string smth;
        if (ss >> smth) {
          throw ParseError("unknown argument");
        }
        reg.list();
      } else if (line == "undo") {
        std::string smth;
        if (ss >> smth) {
          throw ParseError("unknown argument");
        }
        reg.undo();
      } else if (line == "mean") {
        std::string smth;
        if (ss >> smth) {
          throw ParseError("unknown argument");
        }
        reg.mean();
      } else {
        throw ParseError("unknown command");
      }
    } catch(const LabError& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
  return 0;
}
