#pragma once

#include <string>
#include <vector>

#include "model.h"

class HashTable {
public:
    explicit HashTable(int capacity = 101);

    // Вставка больного. false — если ключ уже есть или таблица переполнена.
    bool insert(const Patient& p);

    // Поиск по регистрационному номеру. nullptr — не найден.
    const Patient* find(const std::string& regNumber) const;

    // Удаление по регистрационному номеру. false — если не найден.
    bool remove(const std::string& regNumber);

    // Полная очистка таблицы.
    void clear();

    bool empty() const {
        return count_ == 0;
    }
    int size() const {
        return count_;
    }
    int capacity() const {
        return capacity_;
    }

    // Все больные из занятых ячеек (порядок — по индексам таблицы).
    std::vector<Patient> items() const;

    // Диагностический вывод внутреннего устройства таблицы: индекс ячейки,
    // её состояние и ключ. Используется для демонстрации коллизий.
    void dump() const;

    // Открытые хеш-функции — вынесены для наглядности и для печати в dump().
    int h1(const std::string& key) const;
    int h2(const std::string& key) const;

private:
    enum class State { EMPTY, OCCUPIED, DELETED };

    struct Slot {
        Patient data;
        State state = State::EMPTY;
    };

    static unsigned long long encode(const std::string& key);  // строка -> число

    std::vector<Slot> table_;
    int capacity_;
    int r_;      // простое R < m для второй хеш-функции
    int count_;  // число занятых ячеек
};
