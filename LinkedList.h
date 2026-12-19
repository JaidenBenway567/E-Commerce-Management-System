#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <iostream>
using namespace std;
template <typename T>

class LinkedList 
{
private:
    struct Node 
    {
        T data;
        Node* next;

        Node(const T& value) 
        {
            data = value;
            next = nullptr;
        }
    };

    Node* head;
    int count;

public:
    LinkedList() 
    {
        head = nullptr;
        count = 0;
    }

    ~LinkedList() 
    {
        clear();
    }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool add(const T& value) 
    {
        Node* newNode = new Node(value);

        if (head == nullptr) 
            head = newNode;
        else 
        {
            Node* current = head;
            while (current->next != nullptr) 
            {
                current = current->next;
            }
            current->next = newNode;
        }
        ++count;
        return true;
    }

    bool removeAt(int index) 
    {
        if (index < 0 || index >= count) 
            return false;
        Node* toDelete = nullptr;

        if (index == 0) 
        {
            toDelete = head;
            head = head->next;
        } 
        else 
        {
            Node* previous = head;
            for (int i = 0; i < index - 1; ++i) 
            {
                previous = previous->next;
            }
            toDelete = previous->next;
            previous->next = toDelete->next;
        }

        delete toDelete;
        --count;
        return true;
    }

    T* findById(int id) 
    {
        Node* current = head;
        while (current != nullptr) 
        {
            if (current->data.id == id) return &current->data;
            current = current->next;
        }
        return nullptr;
    }

    const T* findById(int id) const 
    {
        Node* current = head;
        while (current != nullptr) 
        {
            if (current->data.id == id) return &current->data;
            current = current->next;
        }
        return nullptr;
    }

    void display() const 
    {
        if (head == nullptr) 
        {
            cout << "No records found.\n";
            return;
        }

        Node* current = head;
        while (current != nullptr) 
        {
            current->data.display();
            current = current->next;
        }
    }

    int size() const {return count;}
    bool empty() const {return head == nullptr;}
    int copyToArray(T* output, int capacity) const 
    {
        Node* current = head;
        int i = 0;

        while (current != nullptr && i < capacity) 
        {
            output[i++] = current->data;
            current = current->next;
        }
        return i;
    }

    void clear() 
    {
        while (head != nullptr) 
        {
            Node* oldHead = head;
            head = head->next;
            delete oldHead;
        }
        count = 0;
    }
};

#endif
