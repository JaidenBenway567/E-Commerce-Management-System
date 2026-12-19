#ifndef SORTING_H
#define SORTING_H

#include "Product.h"
#include <string>
using namespace std;
template <typename T, typename Compare>

void bubbleSort(T data[], int size, Compare comesBefore) 
{
    for (int pass = 0; pass < size - 1; ++pass) 
    {
        bool swapped = false;

        for (int i = 0; i < size - pass - 1; ++i) 
        {
            if (comesBefore(data[i + 1], data[i])) 
            {
                T temp = data[i];
                data[i] = data[i + 1];
                data[i + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) 
            break;
    }
}

struct ProductNameAscending 
{
    bool operator()(const Product& a, const Product& b) const 
    {
        return a.name < b.name;
    }
};

struct ProductPriceAscending 
{
    bool operator()(const Product& a, const Product& b) const 
    {
        return a.price < b.price;
    }
};

struct ProductStockDescending 
{
    bool operator()(const Product& a, const Product& b) const 
    {
        return a.stock > b.stock;
    }
};

#endif
