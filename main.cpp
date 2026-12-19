#include <iostream>
#include <iomanip>
#include <limits>
#include "Product.h"
#include "Customer.h"
#include "LinkedList.h"
#include "ProductBST.h"
#include "HashTable.h"
#include "PriorityQueue.h"
#include "Sorting.h"
#include "Graph.h"
using namespace std;

const int MAX_PRODUCTS = 200;

void clearInput() 
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) 
{
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) 
        {
            clearInput();
            return value;
        }
        cout << "Please enter a whole number.\n";
        clearInput();
    }
}

double readDouble(const string& prompt) 
{
    double value;
    while (true) 
    {
        cout << prompt;
        if (cin >> value) 
        {
            clearInput();
            return value;
        }
        cout << "Please enter a valid number.\n";
        clearInput();
    }
}

void printMenu() 
{
    cout << "\n========== E-COMMERCE MANAGEMENT SYSTEM ==========\n"
         << "1. Add product\n"
         << "2. Display all products\n"
         << "3. Search for product (BST)\n"
         << "4. Sort products\n"
         << "5. Register customer\n"
         << "6. Display customers\n"
         << "7. Place order\n"
         << "8. Display pending orders\n"
         << "9. Process next order\n"
         << "10. Display warehouse routes\n"
         << "11. Find shortest shipping route\n"
         << "0. Exit\n"
         << "==================================================\n";
}

int main() 
{
    LinkedList<Product> products;
    LinkedList<Customer> customers;
    ProductBST productTree;
    CustomerHashTable customerTable;
    OrderPriorityQueue pendingOrders;
    WarehouseGraph warehouses;

    int nextOrderId = 1001;
    int north = warehouses.addWarehouse("North Warehouse");
    int south = warehouses.addWarehouse("South Warehouse");
    int east = warehouses.addWarehouse("East Warehouse");
    int west = warehouses.addWarehouse("West Warehouse");
    warehouses.addRoute(north, south, 12);
    warehouses.addRoute(north, east, 8);
    warehouses.addRoute(east, south, 5);
    warehouses.addRoute(south, west, 7);
    warehouses.addRoute(east, west, 14);

    cout << fixed << setprecision(2);
    cout << "Welcome to the E-Commerce Order and Inventory Management System!\n";

    bool running = true;
    while (running) 
    {
        printMenu();
        int choice = readInt("Select an option: ");

        if (choice == 1) 
        {
            int id = readInt("Product ID: ");
            if (id <= 0) 
            {
                cout << "Product ID must be a positive number.\n";
                continue;
            }
            if (products.findById(id) != nullptr) 
            {
                cout << "A product with that ID already exists.\n";
                continue;
            }

            string name;
            cout << "Product name: ";
            getline(cin, name);
            double price = readDouble("Price: $");
            int stock = readInt("Initial stock: ");

            if (name.empty() || price < 0 || stock < 0) 
            {
                cout << "Name cannot be empty; price and stock cannot be negative.\n";
                continue;
            }

            Product product(id, name, price, stock);
            products.add(product);
            productTree.insert(product);
            cout << "Product added successfully.\n";
        }
        else if (choice == 2) 
        {
            cout << "\n--- Product Inventory ---\n";
            products.display();
        }
        else if (choice == 3) 
        {
            int id = readInt("Enter product ID to search for: ");
            Product* found = productTree.search(id);
            if (found != nullptr) found->display();
            else cout << "Product not found.\n";
        }
        else if (choice == 4) 
        {
            if (products.empty()) 
            {
                cout << "There are no products to sort.\n";
                continue;
            }

            Product sorted[MAX_PRODUCTS];
            int amount = products.copyToArray(sorted, MAX_PRODUCTS);

            cout << "Sort by: 1. Name  2. Price  3. Stock (highest first)\n";
            int sortChoice = readInt("Choice: ");

            if (sortChoice == 1)
                bubbleSort(sorted, amount, ProductNameAscending());
            else if (sortChoice == 2)
                bubbleSort(sorted, amount, ProductPriceAscending());
            else if (sortChoice == 3)
                bubbleSort(sorted, amount, ProductStockDescending());
            else 
            {
                cout << "Invalid sorting option.\n";
                continue;
            }

            cout << "\n--- Sorted Products ---\n";
            for (int i = 0; i < amount; ++i) sorted[i].display();
        }
        else if (choice == 5) 
        {
            int id = readInt("Customer ID: ");
            if (id <= 0) 
            {
                cout << "Customer ID must be a positive number.\n";
                continue;
            }
            if (customerTable.search(id) != nullptr) 
            {
                cout << "A customer with that ID already exists.\n";
                continue;
            }

            string name, email;
            cout << "Customer name: ";
            getline(cin, name);
            cout << "Customer email: ";
            getline(cin, email);

            if (name.empty() || email.empty()) 
            {
                cout << "Name and email cannot be empty.\n";
                continue;
            }

            Customer customer(id, name, email);
            customers.add(customer);
            customerTable.insert(customer);
            cout << "Customer registered successfully.\n";
        }
        else if (choice == 6) 
        {
            cout << "\n--- Registered Customers ---\n";
            customers.display();
        }
        else if (choice == 7) 
        {
            int customerId = readInt("Customer ID: ");
            if (customerTable.search(customerId) == nullptr) 
            {
                cout << "Customer does not exist. Register the customer first.\n";
                continue;
            }

            int productId = readInt("Product ID: ");
            Product* product = products.findById(productId);
            if (product == nullptr) 
            {
                cout << "Product not found.\n";
                continue;
            }

            int quantity = readInt("Quantity: ");
            if (quantity <= 0 || quantity > product->stock) 
            {
                cout << "Invalid quantity or insufficient stock. Available: "
                     << product->stock << '\n';
                continue;
            }

            int urgentChoice = readInt("Urgent order? (1 = yes, 0 = no): ");
            if (urgentChoice != 0 && urgentChoice != 1) 
            {
                cout << "Please enter 1 or 0.\n";
                continue;
            }

            Order order(nextOrderId++, customerId, productId, quantity, urgentChoice == 1);
            if (pendingOrders.push(order)) 
            {
                product->stock -= quantity;
                Product* treeProduct = productTree.search(productId);
                if (treeProduct != nullptr) treeProduct->stock = product->stock;
                cout << "Order placed. Order number: " << order.orderId << '\n';
            } 
            else
                cout << "The order queue is full. Order was not placed.\n";
        }
        else if (choice == 8) 
        {
            cout << "\n--- Pending Orders (heap array) ---\n";
            pendingOrders.display();
        }
        else if (choice == 9) 
        {
            Order order;
            if (pendingOrders.pop(order)) 
            {
                cout << "Processing order:\n";
                order.display();
                cout << "Order processed successfully.\n";
            } 
            else 
                cout << "There are no pending orders.\n";
        }
        else if (choice == 10) 
            warehouses.display();
        else if (choice == 11) 
        {
            if (warehouses.size() == 0) 
            {
                cout << "No warehouses are available.\n";
                continue;
            }
            warehouses.display();
            int start = readInt("Starting warehouse number: ");
            int destination = readInt("Destination warehouse number: ");
            warehouses.shortestRoute(start, destination);
        }
        else if (choice == 0) 
        {
            running = false;
            cout << "Thank you for using the system!\n";
        }
        else 
                    cout << "Invalid option. Please try again.\n";
    }

    return 0;
}
