
#include <iostream>
using namespace std;

const int V = 6;

// Adjacency Matrix
int adj[V][V] = {0};

// Visited array
bool visited[V] = {false};


// Add edge in an undirected graph
void addEdge(int u, int v)
{
    adj[u][v] = 1;
    adj[v][u] = 1;
}


// Display Adjacency Matrix
void printMatrix()
{
    cout << "\nAdjacency Matrix:\n";

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            cout << adj[i][j] << " ";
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

        for (int v = 0; v < V; v++)
        {
            if (adj[u][v] == 1 && visited[v] == false)
            {
                visited[v] = true;
                q[rear++] = v;
            }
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

    for (int v = 0; v < V; v++)
    {
        if (adj[u][v] == 1 && visited[v] == false)
        {
            DFS(v);
        }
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

    // Display Adjacency Matrix
    printMatrix();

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
















//Weighted Graph

#include <iostream>
using namespace std;

const int V = 6;

// Weighted Adjacency Matrix
int adj[V][V] = {0};

bool visited[V] = {false};


// Add weighted edge
void addEdge(int u, int v, int w)
{
    adj[u][v] = w;
    adj[v][u] = w;
}


// Display Adjacency Matrix
void printMatrix()
{
    cout << "\nWeighted Adjacency Matrix:\n";

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            cout << adj[i][j] << " ";
        }

        cout << endl;
    }
}


// BFS using Queue
void BFS(int start)
{
    int q[V];
    int front = 0, rear = 0;

    visited[start] = true;
    q[rear++] = start;

    cout << "\nBFS: ";

    while (front < rear)
    {
        int u = q[front++];

        cout << u << " ";

        for (int v = 0; v < V; v++)
        {
            if (adj[u][v] != 0 && visited[v] == false)
            {
                visited[v] = true;
                q[rear++] = v;
            }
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

    for (int v = 0; v < V; v++)
    {
        if (adj[u][v] != 0 && visited[v] == false)
        {
            DFS(v);
        }
    }
}


int main()
{
    // Add edges with weights
    addEdge(0, 1, 5);
    addEdge(0, 2, 3);
    addEdge(1, 3, 7);
    addEdge(1, 4, 2);
    addEdge(2, 4, 6);
    addEdge(3, 5, 4);
    addEdge(4, 5, 8);

    // Display matrix
    printMatrix();

    // Perform BFS
    BFS(0);

    // Reset visited
    resetVisited();

    // Perform DFS
    cout << "\nDFS: ";
    DFS(0);

    cout << endl;

    return 0;
}
