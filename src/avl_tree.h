#pragma once

#include <string>
#include <vector>

#include "model.h"

class AvlTree {
public:
    AvlTree() = default;
    ~AvlTree() {
        clear();
    }

    AvlTree(const AvlTree&)            = delete;
    AvlTree& operator=(const AvlTree&) = delete;

    // Вставка врача. false — если врач с таким ФИО уже есть.
    bool insert(const Doctor& d);

    // Удаление по ФИО. false — если не найден.
    bool remove(const std::string& fio);

    // Поиск по ФИО. nullptr — не найден.
    const Doctor* find(const std::string& fio) const;

    void clear();

    bool empty() const {
        return root_ == nullptr;
    }

    int size() const {
        return count_;
    }

    std::vector<Doctor> inorder() const;

private:
    struct Node {
        Doctor data;
        Node* left  = nullptr;
        Node* right = nullptr;
        int height  = 1;
    };

    static int height(Node* n) {
        return n ? n->height : 0;
    }
    static int balanceFactor(Node* n);
    static void updateHeight(Node* n);
    static Node* rotateRight(Node* n);
    static Node* rotateLeft(Node* n);
    static Node* balance(Node* n);
    static Node* minNode(Node* n);

    Node* insert(Node* n, const Doctor& d, bool& inserted);
    Node* remove(Node* n, const std::string& fio, bool& removed);
    void destroy(Node* n);

    Node* root_ = nullptr;
    int count_  = 0;
};
