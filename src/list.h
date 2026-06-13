#pragma once

#include <string>
#include <vector>

#include "model.h"

class ReferralList {
public:
    ReferralList();
    ~ReferralList();

    ReferralList(const ReferralList&)            = delete;
    ReferralList& operator=(const ReferralList&) = delete;

    // Добавление направления с поддержанием упорядоченности по ФИО врача.
    void addOrdered(const Referral& r);

    // Есть ли уже направление к данному врачу на указанные дату и время
    // (проверка правила 9.4.12).
    bool existsForDoctorAt(
        const std::string& doctorFio, const std::string& date, const std::string& time
    ) const;

    // Удаление одного направления, совпадающего по всем четырём полям.
    bool removeOne(const Referral& r);

    // Удаление всех направлений данного больного (каскад при удалении больного).
    int removeByPatient(const std::string& regNumber);

    // Удаление всех направлений к данному врачу (каскад при удалении врача).
    int removeByDoctor(const std::string& doctorFio);

    void clear();
    bool empty() const {
        return size_ == 0;
    }
    int size() const {
        return size_;
    }

    // Все направления в текущем (упорядоченном) порядке: от первого к последнему.
    std::vector<Referral> items() const;

    // Сортировка ПОДСЧЁТОМ по ключу «ФИО врача».
    void countingSort();

private:
    struct Node {
        Referral data;
        Node* prev;
        Node* next;
    };

    Node* head_;
    int size_;

    void pushBack(const Referral& r);
    void unlink(Node* n);
};
