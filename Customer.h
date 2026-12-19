#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
#include <string>
using namespace std;

struct Customer 
{
    int id;
    string name;
    string email;

    Customer() 
    {
        id = 0;
        name = "";
        email = "";
    }

    Customer(int customerId, string customerName, string customerEmail) 
    {
        id = customerId;
        name = customerName;
        email = customerEmail;
    }

    void display() const 
    { 
        cout << "Customer ID: " << id << " | " << name << " | Email: " << email << '\n';
    }
};

#endif
