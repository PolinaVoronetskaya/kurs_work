#include "hash_table.h"

#include <iostream>

namespace {
// Возвращает наибольшее простое число, строго меньшее n (для R < m).
int largestPrimeBelow(int n) {
    auto isPrime = [](int x) {
        if (x < 2)
            return false;
        for (int d = 2; d * d <= x; ++d)
            if (x % d == 0)
                return false;
        return true;
    };
    for (int x = n - 1; x >= 2; --x)
        if (isPrime(x))
            return x;
    return 2;
}
}  // namespace

HashTable::HashTable(int capacity)
    : table_(capacity), capacity_(capacity), r_(largestPrimeBelow(capacity)), count_(0) {}

// Полиномиальное свёртывание строки в число (схема Горнера по основанию 31).
unsigned long long HashTable::encode(const std::string& key) {
    unsigned long long code = 0;
    for (unsigned char ch : key)
        code = code * 31 + ch;
    return code;
}

int HashTable::h1(const std::string& key) const {
    return static_cast<int>(encode(key) % capacity_);
}

int HashTable::h2(const std::string& key) const {
    // h2 ∈ [1, r_], никогда не равна 0 — обязательное условие двойного
    // хеширования. Так как m простое, gcd(h2, m) = 1, и пробы покрывают
    // всю таблицу.
    return static_cast<int>(r_ - (encode(key) % r_));
}

bool HashTable::insert(const Patient& p) {
    const std::string& key = p.regNumber;
    const int step         = h2(key);
    int firstFree          = -1;  // первая свободная (EMPTY или DELETED) ячейка в цепочке

    for (int i = 0; i < capacity_; ++i) {
        int idx       = (h1(key) + i * step) % capacity_;
        const Slot& s = table_[idx];

        if (s.state == State::OCCUPIED) {
            if (s.data.regNumber == key)
                return false;  // дубликат ключа
        } else {               // EMPTY или DELETED
            if (firstFree == -1)
                firstFree = idx;
            // На EMPTY цепочка проб заканчивается — дубликата дальше нет.
            if (s.state == State::EMPTY)
                break;
        }
    }

    if (firstFree == -1)
        return false;  // таблица переполнена

    table_[firstFree].data  = p;
    table_[firstFree].state = State::OCCUPIED;
    ++count_;
    return true;
}

const Patient* HashTable::find(const std::string& regNumber) const {
    const int step = h2(regNumber);
    for (int i = 0; i < capacity_; ++i) {
        int idx       = (h1(regNumber) + i * step) % capacity_;
        const Slot& s = table_[idx];

        if (s.state == State::EMPTY)
            return nullptr;  // конец цепочки проб — ключа нет
        if (s.state == State::OCCUPIED && s.data.regNumber == regNumber)
            return &s.data;
        // State::DELETED — продолжаем поиск
    }
    return nullptr;
}

bool HashTable::remove(const std::string& regNumber) {
    const int step = h2(regNumber);
    for (int i = 0; i < capacity_; ++i) {
        int idx = (h1(regNumber) + i * step) % capacity_;
        Slot& s = table_[idx];

        if (s.state == State::EMPTY)
            return false;
        if (s.state == State::OCCUPIED && s.data.regNumber == regNumber) {
            s.state = State::DELETED;  // надгробие, цепочку проб не рвём
            s.data  = Patient{};
            --count_;
            return true;
        }
    }
    return false;
}

void HashTable::clear() {
    for (Slot& s : table_) {
        s.state = State::EMPTY;
        s.data  = Patient{};
    }
    count_ = 0;
}

std::vector<Patient> HashTable::items() const {
    std::vector<Patient> result;
    result.reserve(count_);
    for (const Slot& s : table_)
        if (s.state == State::OCCUPIED)
            result.push_back(s.data);
    return result;
}

void HashTable::dump() const {
    std::cout << "  Хеш-таблица больных (размер m=" << capacity_ << ", R=" << r_ << ", занято "
              << count_ << "):\n";
    for (int i = 0; i < capacity_; ++i) {
        const Slot& s = table_[i];
        if (s.state == State::OCCUPIED) {
            std::cout << "    [" << i << "] " << s.data.regNumber
                      << "  (h1=" << h1(s.data.regNumber) << ", h2=" << h2(s.data.regNumber)
                      << ")  " << s.data.fio << "\n";
        } else if (s.state == State::DELETED) {
            std::cout << "    [" << i << "] <удалено>\n";
        }
    }
}
