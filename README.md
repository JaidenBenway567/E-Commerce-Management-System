# E-Commerce Order and Inventory Management System

## Overview

This project is a C++ E-Commerce Order and Inventory Management System. It allows users to manage products, customers, and orders by using different data structures and algorithms.

## Features

- Add and display products
- Search for products by ID
- Register and search for customers
- Place regular and urgent orders
- Process orders based on priority
- Sort products by different attributes
- Manage warehouse connections
- Calculate shortest warehouse routes using Dijkstra's algorithm

## Data Structures and Algorithms

- **Singly Linked List:** Stores product and customer records.
- **Binary Search Tree:** Organizes products by ID for searching.
- **Hash Table:** Stores and searches customers using customer IDs.
- **Priority Queue (Max Heap):** Prioritizes urgent orders.
- **Weighted Graph:** Represents warehouse connections using an adjacency matrix.
- **Dijkstra's Algorithm:** Finds the shortest route between warehouses.
- **Bubble Sort:** Sorts products by selected attributes.

## Requirements

- C++ compiler 

## How to Compile

Open a terminal in the project directory and run:

```bash
g++ main.cpp -o ecommerce
```

## How to Run

```powershell
.\ecommerce.exe
```
