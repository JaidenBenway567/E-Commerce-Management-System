#ifndef PRODUCT_H
#define PRODUCT_H

#include <iostream>
#include <string>
using namespace std;

struct Product 
{
    int id;
    string name;
    double price;
    int stock;

    Product() 
    {
        id = 0;
        name = "";
        price = 0.0;
        stock = 0;
    }

    Product(int productId, string productName, double productPrice, int quantity) 
    {
        id = productId;
        name = productName;
        price = productPrice;
        stock = quantity;
    }

    void display() const 
    {
        cout << "ID: " << id << " | " << name << " | Price: $" << price << " | Stock: " << stock << '\n';
    }
};

#endif
