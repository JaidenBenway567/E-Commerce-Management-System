#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "Customer.h"
#include <iostream>
using namespace std;

class CustomerHashTable 
{
private:
    static const int TABLE_SIZE = 17;

    struct Node 
    {
        Customer customer;
        Node* next;
        Node(const Customer& value) 
        {
            customer = value;
            next = nullptr;
        }
    };

    Node* buckets[TABLE_SIZE];

    int hashFunction(int id) const 
    {
        return id % TABLE_SIZE;
    }

public:
    CustomerHashTable() 
    {
        for (int i = 0; i < TABLE_SIZE; ++i) buckets[i] = nullptr;
    }

    ~CustomerHashTable() 
    {
        for (int i = 0; i < TABLE_SIZE; ++i) 
        {
            Node* current = buckets[i];
            while (current != nullptr) 
            {
                Node* old = current;
                current = current->next;
                delete old;
            }
        }
    }

    CustomerHashTable(const CustomerHashTable&) = delete;
    CustomerHashTable& operator=(const CustomerHashTable&) = delete;

    bool insert(const Customer& customer) 
    {
        if (search(customer.id) != nullptr) return false;

        int index = hashFunction(customer.id);
        Node* newNode = new Node(customer);
        newNode->next = buckets[index];
        buckets[index] = newNode;
        return true;
    }

    Customer* search(int id) 
    {
        int index = hashFunction(id);
        Node* current = buckets[index];

        while (current != nullptr) 
        {
            if (current->customer.id == id) return &current->customer;
            current = current->next;
        }
        return nullptr;
    }

    void display() const 
    {
        bool found = false;
        for (int i = 0; i < TABLE_SIZE; ++i) 
        {
            Node* current = buckets[i];
            while (current != nullptr) 
            {
                current->customer.display();
                current = current->next;
                found = true;
            }
        }
        if (!found) 
            cout << "No customers found.\n";
    }
};

#endif
