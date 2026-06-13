#include "avl_tree.h"

#include <algorithm>
#include <stack>

int AvlTree::balanceFactor(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

void AvlTree::updateHeight(Node* n) {
    n->height = 1 + std::max(height(n->left), height(n->right));
}

// Малое правое вращение вокруг узла n.
AvlTree::Node* AvlTree::rotateRight(Node* n) {
    Node* l  = n->left;
    n->left  = l->right;
    l->right = n;
    updateHeight(n);
    updateHeight(l);
    return l;
}

// Малое левое вращение вокруг узла n.
AvlTree::Node* AvlTree::rotateLeft(Node* n) {
    Node* r  = n->right;
    n->right = r->left;
    r->left  = n;
    updateHeight(n);
    updateHeight(r);
    return r;
}

// Восстановление балансировки узла. Покрывает все четыре случая:
// LL, LR (через левое поддерево) и RR, RL (через правое поддерево).
AvlTree::Node* AvlTree::balance(Node* n) {
    updateHeight(n);
    int bf = balanceFactor(n);

    if (bf > 1) {  // перевес влево
        if (balanceFactor(n->left) < 0)
            n->left = rotateLeft(n->left);  // случай LR
        return rotateRight(n);              // случай LL
    }
    if (bf < -1) {  // перевес вправо
        if (balanceFactor(n->right) > 0)
            n->right = rotateRight(n->right);  // случай RL
        return rotateLeft(n);                  // случай RR
    }
    return n;
}

AvlTree::Node* AvlTree::minNode(Node* n) {
    while (n->left)
        n = n->left;
    return n;
}

bool AvlTree::insert(const Doctor& d) {
    bool inserted = false;
    root_         = insert(root_, d, inserted);
    if (inserted)
        ++count_;
    return inserted;
}

AvlTree::Node* AvlTree::insert(Node* n, const Doctor& d, bool& inserted) {
    if (!n) {
        inserted = true;
        return new Node{d};
    }
    if (d.fio < n->data.fio)
        n->left = insert(n->left, d, inserted);
    else if (d.fio > n->data.fio)
        n->right = insert(n->right, d, inserted);
    else
        return n;  // дубликат ключа — не вставляем

    return balance(n);
}

bool AvlTree::remove(const std::string& fio) {
    bool removed = false;
    root_        = remove(root_, fio, removed);
    if (removed)
        --count_;
    return removed;
}

AvlTree::Node* AvlTree::remove(Node* n, const std::string& fio, bool& removed) {
    if (!n)
        return nullptr;

    if (fio < n->data.fio) {
        n->left = remove(n->left, fio, removed);
    } else if (fio > n->data.fio) {
        n->right = remove(n->right, fio, removed);
    } else {
        removed = true;
        if (!n->left || !n->right) {  // 0 или 1 потомок
            Node* child = n->left ? n->left : n->right;
            delete n;
            return child;
        }
        // 2 потомка: заменяем данными на минимальный узел правого поддерева.
        Node* succ = minNode(n->right);
        n->data    = succ->data;
        bool dummy = false;
        n->right   = remove(n->right, succ->data.fio, dummy);
    }
    return balance(n);
}

const Doctor* AvlTree::find(const std::string& fio) const {
    Node* n = root_;
    while (n) {
        if (fio < n->data.fio)
            n = n->left;
        else if (fio > n->data.fio)
            n = n->right;
        else
            return &n->data;
    }
    return nullptr;
}

void AvlTree::destroy(Node* n) {
    if (!n)
        return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

void AvlTree::clear() {
    destroy(root_);
    root_  = nullptr;
    count_ = 0;
}

std::vector<Doctor> AvlTree::inorder() const {
    std::vector<Doctor> result;
    result.reserve(count_);

    std::stack<Node*> stack;
    Node* current = root_;
    while (current || !stack.empty()) {
        while (current) {  // уходим в левое поддерево до упора
            stack.push(current);
            current = current->left;
        }
        current = stack.top();      // корень поддерева
        stack.pop();
        result.push_back(current->data);
        current = current->right;   // переходим в правое поддерево
    }
    return result;
}
