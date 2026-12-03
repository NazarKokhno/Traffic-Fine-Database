#pragma once
#include <iostream>
#include "ViolationList.h"

template <class T>
class BinarySearchTree
{
public:
    struct Node
    {
        T key;
        ViolationList violations;

        Node* left = nullptr;
        Node* right = nullptr;
        Node* parent = nullptr;
    };

    BinarySearchTree() = default;
    ~BinarySearchTree() { clear(); }

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    Node* root() const { return root_; }
    bool empty() const { return root_ == nullptr; }

    Node* insert(const T& value);
    Node* find(const T& value) const;

    static Node* minimum(Node* node);
    static Node* maximum(Node* node);
    static Node* successor(Node* node);
    static Node* predecessor(Node* node);


    void remove(Node* node);
    void removeSubtree(Node* node);
    void clear();

    void print(std::ostream& out = std::cout) const;

    void addViolation(const T& carNumber, const string& description, double fine);
    void printByNumber(const T& carNumber) const;
    void printByRange(const T& min, const T& max) const;

private:
    Node* root_ = nullptr;
    void transplant(Node* target, Node* replacement);
    static void destroySubtree(Node* node);
    static void printSubtree(const Node* node, std::ostream& out);
    void printRange(const Node* node, const T& min, const T& max) const;
};

template <class T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::insert(const T& value)
{
    Node* parent = nullptr;
    Node* current = root_;
    bool goLeft = false;

    while (current != nullptr)
    {
        parent = current;
        goLeft = value < current->key;
        current = goLeft ? current->left : current->right;
    }

    Node* newNode = new Node;
    newNode->key = value;
    newNode->parent = parent;

    if (parent == nullptr)
        root_ = newNode;
    else if (goLeft)
        parent->left = newNode;
    else
        parent->right = newNode;

    return newNode;
}

template <class T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::find(const T& value) const
{
    Node* current = root_;

    while (current != nullptr)
    {
        if (value < current->key)
            current = current->left;
        else if (current->key < value)
            current = current->right;
        else
            return current;
    }

    return nullptr;
}

template <class T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::minimum(Node* node)
{
    while (node != nullptr && node->left != nullptr)
        node = node->left;
    return node;
}

template <class T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::maximum(Node* node)
{
    while (node != nullptr && node->right != nullptr)
        node = node->right;
    return node;
}

template <class T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::successor(Node* node)
{
    if (node == nullptr)
        return nullptr;

    if (node->right != nullptr)
        return minimum(node->right);

    Node* parent = node->parent;
    while (parent != nullptr && node == parent->right)
    {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

template <class T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::predecessor(Node* node)
{
    if (node == nullptr)
        return nullptr;

    if (node->left != nullptr)
        return maximum(node->left);

    Node* parent = node->parent;
    while (parent != nullptr && node == parent->left)
    {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

template <class T>
void BinarySearchTree<T>::transplant(Node* target, Node* replacement)
{
    if (target->parent == nullptr)
        root_ = replacement;
    else if (target == target->parent->left)
        target->parent->left = replacement;
    else
        target->parent->right = replacement;

    if (replacement != nullptr)
        replacement->parent = target->parent;
}

// Видалення одного вузла. Переставляються покажчики, а не копіюються
// значення, тому покажчики на інші вузли залишаються дійсними.
template <class T>
void BinarySearchTree<T>::remove(Node* node)
{
    if (node == nullptr)
        return;

    if (node->left == nullptr)
    {
        transplant(node, node->right);
    }
    else if (node->right == nullptr)
    {
        transplant(node, node->left);
    }
    else
    {
        // Два нащадки: на місце вузла стає його наступник
        Node* next = minimum(node->right);

        if (next->parent != node)
        {
            transplant(next, next->right);
            next->right = node->right;
            next->right->parent = next;
        }

        transplant(node, next);
        next->left = node->left;
        next->left->parent = next;
    }

    delete node;
}

template <class T>
void BinarySearchTree<T>::removeSubtree(Node* node)
{
    if (node == nullptr)
        return;

    transplant(node, nullptr);
    destroySubtree(node);
}

template <class T>
void BinarySearchTree<T>::clear()
{
    destroySubtree(root_);
    root_ = nullptr;
}

template <class T>
void BinarySearchTree<T>::destroySubtree(Node* node)
{
    if (node == nullptr)
        return;

    destroySubtree(node->left);
    destroySubtree(node->right);
    delete node;
}

template <class T>
void BinarySearchTree<T>::print(std::ostream& out) const
{
    printSubtree(root_, out);
    out << '\n';
}

template <class T>
void BinarySearchTree<T>::printSubtree(const Node* node, std::ostream& out)
{
    if (node == nullptr)
        return;

    printSubtree(node->left, out);

    out << "Car: " << node->key << "\n";
    node->violations.print();

    printSubtree(node->right, out);
}

template <class Node>
void showNode(const Node* node)
{
    if (node != nullptr)
        std::cout << node->key << " (Address: " << node << ")\n";
    else
        std::cout << "nullptr\n";
}

template <class T>
void BinarySearchTree<T>::addViolation(
    const T& carNumber,
    const string& description,
    double fine)
{
    Node* carNode = find(carNumber);

    if (carNode == nullptr)
        carNode = insert(carNumber);

    carNode->violations.addViolation(description, fine);
}

template <class T>
void BinarySearchTree<T>::printByNumber(const T& carNumber) const
{
    const Node* carNode = find(carNumber);

    if (carNode == nullptr)
    {
        cout << "Car not found" << endl;
        return;
    }

    cout << "Car: " << carNode->key << endl;
    carNode->violations.print();
}

template <class T>
void BinarySearchTree<T>::printRange(const Node* node, const T& min, const T& max) const
{
    if (node == nullptr)
        return;
    

    if (node->key >= min && node->key <= max)
    {
        cout << "Car: " << node->key << endl;
        node->violations.print();

    }
    
    if (node->key > min)
    {
        printRange(node->left, min, max);
    }

    if (node->key < max)
    {
        printRange(node->right, min, max);
    }
}


template <class T>
void BinarySearchTree<T>::printByRange(const T& min, const T& max) const
{
    if (min > max)
        return;

    printRange(root_, min, max);
}