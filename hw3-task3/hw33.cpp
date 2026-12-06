// Копирование (copy-and-swap): operator=(const Draft&)
// Сначала делается копия tmp, потом swap(tmp) меняет её местами с текущим объектом.
// Старый массив оказывается в tmp и удаляется вместе с ним.
//
// Перемещение (move-and-swap): operator=(Draft&&)
// Сначала создаётся tmp, который забирает массив у moved, потом swap(tmp).
// Старый массив оказывается в tmp и удаляется вместе с ним.
//
// После move b a   в a ничего нет: show a печатает (empty), а append a text
// начинает новый текст.
//
// copy a a: текст остаётся на месте, ничего не ломается.
// move a a: текст тоже остаётся. tmp забирает массив у a, а потом swap
// возвращает его обратно. После этого append a text работает.
// Черновики лежат в словаре чтобы можно было поддерживать их более удобным образом (особенно если их больше 2)
#include <iostream>
#include <string>
#include <map>
#include <sstream>
class Draft {
public:
    Draft() : data_(nullptr), size_(0), capacity_(0) {}
    ~Draft() {
        delete[] data_;
    }
    Draft(const Draft& other) : data_(nullptr), size_(0), capacity_(0) {
        if (other.size_ > 0) {
            char* new_ptr = new char[other.size_ + 1];
            for (int i = 0; i < other.size_; i++) {
                new_ptr[i] = other.data_[i];
            }
            new_ptr[other.size_] = '\0';
            data_ = new_ptr;
            size_ = other.size_;
            capacity_ = other.size_ + 1;
        }
    }
    void append(const char* s) {
        if (s == nullptr) return;
        int l = 0;
        while (s[l] != '\0') {
            l += 1;
        }
        size_t new_size = size_ + l + 1;
        char* new_ptr = new char[new_size];
        for (int i = 0; i < size_; i++) {
            new_ptr[i] = data_[i];
        }
        for (int i = size_; i < size_ + l; i++) {
            new_ptr[i] = s[i - size_];
        }
        new_ptr[new_size - 1] = '\0';
        delete[] data_;
        data_ = new_ptr;
        size_ += l;
        capacity_ = new_size;
    }
    void append(const std::string& s) {
        append(s.c_str());
    }
    void clear() {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
    }
    friend std::ostream& operator<<(std::ostream& out, const Draft& x) {
        if (x.size_ == 0) {
            out << "(empty)";
            return out;
        }
        for (int i = 0; i < x.size_; i++) {
            out << x.data_[i];
        }
        return out;
    }
    void swap(Draft& other) noexcept {
        char* t_data = data_;
        data_ = other.data_;
        other.data_ = t_data;

        size_t t_size = size_;
        size_ = other.size_;
        other.size_ = t_size;

        size_t t_capacity = capacity_;
        capacity_ = other.capacity_;
        other.capacity_ = t_capacity;
    }
    Draft& operator=(const Draft& other) {
        Draft tmp(other);
        swap(tmp);
        return *this;
    }
    Draft(Draft&& moved) noexcept : data_(moved.data_), size_(moved.size_), capacity_(moved.capacity_) {
        moved.data_ = nullptr;
        moved.size_ = 0;
        moved.capacity_ = 0;
    }
    Draft& operator=(Draft&& moved) noexcept {
        Draft tmp(std::move(moved));
        swap(tmp);
        return *this;
    }
private:
    char* data_;
    size_t size_;
    size_t capacity_;
};

int main() {
    std::map<std::string, Draft> drafts;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream ss(line);
        std::string c;
        if (!(ss >> c)) {
            continue;
        }
        if (c == "quit") {
            break;
        } else if (c == "new") {
            std::string name;
            if (!(ss >> name)) {
                std::cout << "error\n";
                continue;
            }
            drafts[name] = Draft();
        } else if (c == "append") {
            std::string name;
            std::string text;
            if (!(ss >> name >> text)) {
                std::cout << "error\n";
                continue;
            }
            if (drafts.count(name) == 0) {
                std::cout << "error\n";
                continue;
            }
            drafts[name].append(text);
        } else if (c == "copy" || c == "move") {
            std::string dst, src;
            if (!(ss >> dst >> src)) {
                std::cout << "error\n";
                continue;
            }
            if (drafts.count(dst) == 0 || drafts.count(src) == 0) {
                std::cout << "error\n";
                continue;
            }
            if (c == "copy") {
                drafts[dst] = drafts[src];
            } else {
                drafts[dst] = std::move(drafts[src]);
            }
        } else if (c == "show") {
            std::string name;
            if (!(ss >> name)) {
                std::cout << "error\n";
                continue;
            }
            if (drafts.count(name) == 0) {
                std::cout << "error\n";
                continue;
            }
            std::cout << drafts[name] << "\n";
        } else {
            std::cout << "error\n";
        }
    }
    return 0;
}