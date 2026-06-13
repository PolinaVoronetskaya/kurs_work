#include "list.h"

#include <vector>

ReferralList::ReferralList() : head_(new Node), size_(0) {
    // Пустой циклический список: заголовок замкнут сам на себя.
    head_->next = head_;
    head_->prev = head_;
}

ReferralList::~ReferralList() {
    clear();
    delete head_;
}

void ReferralList::pushBack(const Referral& r) {
    Node* n           = new Node{r, head_->prev, head_};
    head_->prev->next = n;  // бывший последний теперь ссылается на новый
    head_->prev       = n;  // новый становится последним
    ++size_;
}

void ReferralList::unlink(Node* n) {
    n->prev->next = n->next;
    n->next->prev = n->prev;
    delete n;
    --size_;
}

void ReferralList::addOrdered(const Referral& r) {
    pushBack(r);
    countingSort();  // поддерживаем порядок по ФИО врача
}

bool ReferralList::existsForDoctorAt(
    const std::string& doctorFio, const std::string& date, const std::string& time
) const {
    for (Node* p = head_->next; p != head_; p = p->next)
        if (p->data.doctorFio == doctorFio && p->data.date == date && p->data.time == time)
            return true;
    return false;
}

bool ReferralList::removeOne(const Referral& r) {
    for (Node* p = head_->next; p != head_; p = p->next) {
        if (p->data.regNumber == r.regNumber && p->data.doctorFio == r.doctorFio &&
            p->data.date == r.date && p->data.time == r.time) {
            unlink(p);
            return true;
        }
    }
    return false;
}

int ReferralList::removeByPatient(const std::string& regNumber) {
    int removed = 0;
    Node* p     = head_->next;
    while (p != head_) {
        Node* next = p->next;
        if (p->data.regNumber == regNumber) {
            unlink(p);
            ++removed;
        }
        p = next;
    }
    return removed;
}

int ReferralList::removeByDoctor(const std::string& doctorFio) {
    int removed = 0;
    Node* p     = head_->next;
    while (p != head_) {
        Node* next = p->next;
        if (p->data.doctorFio == doctorFio) {
            unlink(p);
            ++removed;
        }
        p = next;
    }
    return removed;
}

void ReferralList::clear() {
    Node* p = head_->next;
    while (p != head_) {
        Node* next = p->next;
        delete p;
        p = next;
    }
    head_->next = head_;
    head_->prev = head_;
    size_       = 0;
}

std::vector<Referral> ReferralList::items() const {
    std::vector<Referral> result;
    result.reserve(size_);
    for (Node* p = head_->next; p != head_; p = p->next)
        result.push_back(p->data);
    return result;
}

void ReferralList::countingSort() {
    if (size_ < 2)
        return;

    // Собираем элементы во временный массив.
    std::vector<Referral> items;
    items.reserve(size_);
    for (Node* p = head_->next; p != head_; p = p->next)
        items.push_back(p->data);

    const int n = static_cast<int>(items.size());
    std::vector<int> pos(n, 0);  // pos[i] — итоговая позиция элемента i

    for (int i = 0; i < n; ++i) {
        int less = 0;
        for (int j = 0; j < n; ++j) {
            if (items[j].doctorFio < items[i].doctorFio)
                ++less;  // строго меньший ключ
            else if (items[j].doctorFio == items[i].doctorFio && j < i)
                ++less;  // равный, но раньше
        }
        pos[i] = less;
    }

    // Раскладываем элементы по вычисленным позициям.
    std::vector<Referral> sorted(n);
    for (int i = 0; i < n; ++i)
        sorted[pos[i]] = items[i];

    // Перезаписываем данные узлов в новом порядке (структура списка сохраняется).
    Node* p = head_->next;
    for (int i = 0; i < n; ++i, p = p->next)
        p->data = sorted[i];
}
