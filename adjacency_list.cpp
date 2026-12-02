
#include <iostream>
using namespace std;

const int V = 6;

// Node for Adjacency List
class Node
{
public:
    int vertex;
    Node* next;

    Node(int v)
    {
        vertex = v;
        next = NULL;
    }
};

// Adjacency List
Node* adj[V] = {NULL};

// Visited array
bool visited[V] = {false};


// Add edge in an undirected graph
void addEdge(int u, int v)
{
    // Add v in u's list
    Node* newNode1 = new Node(v);
    newNode1->next = adj[u];
    adj[u] = newNode1;

    // Add u in v's list
    Node* newNode2 = new Node(u);
    newNode2->next = adj[v];
    adj[v] = newNode2;
}


// Display Adjacency List
void printList()
{
    cout << "\nAdjacency List:\n";

    for (int i = 0; i < V; i++)
    {
        cout << i << " -> ";

        Node* temp = adj[i];

        while (temp != NULL)
        {
            cout << temp->vertex << " ";
            temp = temp->next;
        }

        cout << endl;
    }
}


// BFS using Queue
void BFS(int start)
{
    int q[V];
    int front = 0;
    int rear = 0;

    visited[start] = true;
    q[rear++] = start;

    cout << "\nBFS: ";

    while (front < rear)
    {
        int u = q[front++];

        cout << u << " ";

        Node* temp = adj[u];

        while (temp != NULL)
        {
            int v = temp->vertex;

            if (visited[v] == false)
            {
                visited[v] = true;
                q[rear++] = v;
            }

            temp = temp->next;
        }
    }
}


// Reset visited array
void resetVisited()
{
    for (int i = 0; i < V; i++)
    {
        visited[i] = false;
    }
}


// DFS using Recursion
void DFS(int u)
{
    visited[u] = true;

    cout << u << " ";

    Node* temp = adj[u];

    while (temp != NULL)
    {
        int v = temp->vertex;

        if (visited[v] == false)
        {
            DFS(v);
        }

        temp = temp->next;
    }
}


int main()
{
    // Create graph by adding edges
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(1, 4);
    addEdge(2, 4);
    addEdge(3, 5);
    addEdge(4, 5);

    // Display Adjacency List
    printList();

    // Perform BFS
    BFS(0);

    // Reset visited array before DFS
    resetVisited();

    // Perform DFS
    cout << "\nDFS: ";
    DFS(0);

    cout << endl;

    return 0;
}












