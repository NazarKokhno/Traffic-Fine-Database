#pragma once
#include <iostream>
#include <string>

using namespace std;

class ViolationList
{
private:
    struct Node
    {
        string description;
        double fine = 0;
        Node* next = nullptr;
    };

    Node* head = nullptr;
    Node* tail = nullptr;

public:
    ViolationList() = default;
    ~ViolationList();

    void addViolation(const string& description, double fine);
    void print() const;
};