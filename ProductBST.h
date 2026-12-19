#ifndef PRODUCT_BST_H
#define PRODUCT_BST_H

#include "Product.h"
#include <iostream>
using namespace std;

class ProductBST 
{
private:
    struct Node 
    {
        Product product;
        Node* left;
        Node* right;

        Node(const Product& value) 
        {
            product = value;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;

    Node* insert(Node* node, const Product& product) 
    {
        if (node == nullptr) 
            return new Node(product);
        if (product.id < node->product.id)
            node->left = insert(node->left, product);
        else if (product.id > node->product.id)
            node->right = insert(node->right, product);

        return node;
    }

    Product* search(Node* node, int id) 
    {
        if (node == nullptr) 
            return nullptr;
        if (node->product.id == id) 
            return &node->product;
        if (id < node->product.id)
            return search(node->left, id);
        return search(node->right, id);
    }

    void inOrder(Node* node) const 
    {
        if (node == nullptr) 
            return;
        inOrder(node->left);
        node->product.display();
        inOrder(node->right);
    }

    void destroy(Node* node) 
    {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ProductBST() 
    {
        root = nullptr;
    }
    ~ProductBST() {destroy(root);}
    ProductBST(const ProductBST&) = delete;
    ProductBST& operator=(const ProductBST&) = delete;

    void insert(const Product& product) 
    {
        root = insert(root, product);
    }

    Product* search(int id) 
    {
        return search(root, id);
    }

    void displaySortedById() const 
    {
        if (root == nullptr) 
        {
            cout << "The product tree is empty.\n";
            return;
        }
        inOrder(root);
    }
};

#endif
