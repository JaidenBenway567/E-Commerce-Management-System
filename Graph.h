#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <climits>
#include <string>
using namespace std;

class WarehouseGraph 
{
private:
    static const int MAX_WAREHOUSES = 10;
    string names[MAX_WAREHOUSES];
    int edges[MAX_WAREHOUSES][MAX_WAREHOUSES];
    int count;

public:
    WarehouseGraph() 
    {
        count = 0;
        for (int i = 0; i < MAX_WAREHOUSES; ++i) 
        {
            for (int j = 0; j < MAX_WAREHOUSES; ++j) 
            {
                if (i == j) 
                    edges[i][j] = 0;
                else
                    edges[i][j] = INT_MAX;
            }
        }
    }

    int addWarehouse(const string& name) 
    {
        if (count == MAX_WAREHOUSES) return -1;
        names[count] = name;
        return count++;
    }

    bool addRoute(int from, int to, int distance) 
    {
        if (from < 0 || to < 0 || from >= count || to >= count || distance < 0)
            return false;
        edges[from][to] = distance;
        edges[to][from] = distance;
        return true;
    }

    void display() const 
    {
        if (count == 0) 
        {
            cout << "No warehouses have been added.\n";
            return;
        }

        cout << "Warehouses:\n";
        for (int i = 0; i < count; ++i)
            cout << i << ": " << names[i] << '\n';

        cout << "\nRoutes (distance):\n";
        for (int i = 0; i < count; ++i) 
        {
            for (int j = i + 1; j < count; ++j) 
            {
                if (edges[i][j] != INT_MAX)
                    cout << names[i] << " <-> " << names[j] << " : " << edges[i][j] << '\n';
            }
        }
    }

    void shortestRoute(int start, int destination) const 
    {
        if (start < 0 || destination < 0 || start >= count || destination >= count) 
        {
            cout << "Invalid warehouse number.\n";
            return;
        }

        int distance[MAX_WAREHOUSES];
        int previous[MAX_WAREHOUSES];
        bool visited[MAX_WAREHOUSES] = {};

        for (int i = 0; i < count; ++i) 
        {
            distance[i] = INT_MAX;
            previous[i] = -1;
        }
        distance[start] = 0;

        for (int step = 0; step < count; ++step) 
        {
            int current = -1;
            int smallest = INT_MAX;

            for (int i = 0; i < count; ++i) 
            {
                if (!visited[i] && distance[i] < smallest) 
                {
                    smallest = distance[i];
                    current = i;
                }
            }

            if (current == -1) break;
            visited[current] = true;

            for (int next = 0; next < count; ++next) 
            {
                if (edges[current][next] != INT_MAX && !visited[next] && distance[current] != INT_MAX && distance[current] + edges[current][next] < distance[next]) 
                {
                    distance[next] = distance[current] + edges[current][next];
                    previous[next] = current;
                }
            }
        }

        if (distance[destination] == INT_MAX) 
        {
            cout << "No route connects those warehouses.\n";
            return;
        }

        int path[MAX_WAREHOUSES];
        int pathLength = 0;
        for (int at = destination; at != -1; at = previous[at])
            path[pathLength++] = at;

        cout << "Shortest route: ";
        for (int i = pathLength - 1; i >= 0; --i) 
        {
            cout << names[path[i]];
            if (i > 0) cout << " -> ";
        }
        cout << "\nTotal distance: " << distance[destination] << '\n';
    }

    int size() const {return count;}
};

#endif
