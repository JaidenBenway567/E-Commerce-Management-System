#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <iostream>
#include <string>
using namespace std;

struct Order 
{
    int orderId;
    int customerId;
    int productId;
    int quantity;
    bool urgent;

    Order() 
    {
        orderId = 0;
        customerId = 0;
        productId = 0;
        quantity = 0;
        urgent = false;
    }

    Order(int oid, int cid, int pid, int qty, bool isUrgent) 
    {
        orderId = oid;
        customerId = cid;
        productId = pid;
        quantity = qty;
        urgent = isUrgent;
    }

    void display() const 
    {
        cout << "Order #" << orderId << " | Customer " << customerId << " | Product " << productId << " | Quantity " << quantity << " | " << (urgent ? "URGENT" : "Regular") << '\n';
    }
};

class OrderPriorityQueue 
{
private:
    static const int CAPACITY = 100;
    Order heap[CAPACITY];
    int count;

    bool higherPriority(const Order& a, const Order& b) const 
    {
        if (a.urgent != b.urgent) return a.urgent;
        return a.orderId < b.orderId;
    }

    void swapOrders(int a, int b) 
    {
        Order temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

public:
    OrderPriorityQueue() 
    {
        count = 0;
    }

    bool empty() const {return count ==0;}

    bool push(const Order& order) 
    {
        if (count == CAPACITY) return false;

        int index = count++;
        heap[index] = order;

        while (index > 0) 
        {
            int parent = (index - 1) / 2;
            if (!higherPriority(heap[index], heap[parent])) 
                break;
            swapOrders(index, parent);
            index = parent;
        }
        return true;
    }

    bool pop(Order& result) 
    {
        if (empty()) 
            return false;
        result = heap[0];
        heap[0] = heap[--count];
        int index = 0;
        while (true) 
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int best = index;

            if (left < count && higherPriority(heap[left], heap[best]))
                best = left;
            if (right < count && higherPriority(heap[right], heap[best]))
                best = right;
            if (best == index) 
                break;
            swapOrders(index, best);
            index = best;
        }
        return true;
    }

    void display() const 
    {
        if (empty()) 
        {
            cout << "There are no pending orders.\n";
            return;
        }
        for (int i = 0; i < count; ++i) heap[i].display();
    }
};

#endif
