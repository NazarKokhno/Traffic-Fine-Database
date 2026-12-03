#include "ViolationList.h"

ViolationList::~ViolationList()
{
    Node* current = head;

    while (current != nullptr)
    {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
}

void ViolationList::addViolation(const string& description, double fine)
{
    Node* newNode = new Node;
    newNode->description = description;
    newNode->fine = fine;

    if (head == nullptr)
    {
        head = tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }
}

void ViolationList::print() const
{
    Node* current = head;

    while (current != nullptr)
    {
        cout << "Violation: " << current->description << '\n';
        cout << "Fine: " << current->fine << '\n';

        current = current->next;
    }
}