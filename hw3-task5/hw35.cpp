// Ресурс: лабораторный принтер
// Занятость хранится в счетчике busy_ - если он равен 0, то принтер свободен, иначе занят.
// Страж LabLock (RAII): ресурс захватывается в конструкторе и освобождается только в деструкторе
// Копирование запрещено (= delete), чтобы один ресурс не освобождался дважды.
//
// Реализован метод rename(new_name), он меняет имя ресурса, но захват и освобождение при этом происходят только в конструкторе
// и деструкторе.
//
// RAII сработал в аварийном сценарии -  строка "released lab-printer" выводится раньше ошибки.
// Значит ресурс освобождается деструктором до входа в catch. После catch счётчик busy_ равен 0 (вывод "free").

#include <iostream>
#include <string>
#include <stdexcept>
class LabLock {
public:
    LabLock(std::string name) : name_(name) {
        busy_ += 1;
        std::cout << "acquired " << name_<< "\n";
    }
    ~LabLock() {
        busy_ -= 1;
        std::cout << "released " << name_ << "\n";
    }
    static int busy() {
        return busy_;
    }
    void use() {
        if (busy_ > 0) {
            std::cout << "using " << name_ << "\n";
        }
    }
    void rename(std::string new_name) {
        name_ = new_name;
        std::cout << "renamed: " << name_ << "\n";
    }
    LabLock(const LabLock&) = delete;
    LabLock& operator=(const LabLock&) = delete;
private:
    std::string name_;
    static inline int busy_ = 0;
};
int main() {
    {
        LabLock lock("lab-printer");
        lock.rename("printer");
        lock.use();
    }
    if (LabLock::busy() == 0) {
        std::cout << "free\n";
    } else {
        std::cout << "busy:" << LabLock::busy() << "\n";
    }
    try {
        {
            LabLock lock("lab-printer");
            throw std::runtime_error("simulated failure");
        }
    } catch (const std::exception& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    if (LabLock::busy() == 0) {
        std::cout << "free\n";
    } else {
        std::cout << "busy:" << LabLock::busy() << "\n";
    }
    return 0;
}