#include <iostream>
using namespace std;

const int V = 6;
const int INF = 999999;

// Node for Weighted Adjacency List
class Node
{
public:
    int vertex;
    int weight;
    Node* next;

    Node(int v, int w)
    {
        vertex = v;
        weight = w;
        next = NULL;
    }
};

// Adjacency List
Node* adj[V] = {NULL};


// Add edge in an undirected graph
void addEdge(int u, int v, int w)
{
    // Add v in u's list
    Node* newNode1 = new Node(v, w);
    newNode1->next = adj[u];
    adj[u] = newNode1;

    // Add u in v's list
    Node* newNode2 = new Node(u, w);
    newNode2->next = adj[v];
    adj[v] = newNode2;
}


// Display Adjacency List
void printList()
{
    cout << "\nWeighted Adjacency List:\n";

    for (int i = 0; i < V; i++)
    {
        cout << i << " -> ";

        Node* temp = adj[i];

        while (temp != NULL)
        {
            cout << "(" << temp->vertex
                 << ", " << temp->weight << ") ";

            temp = temp->next;
        }

        cout << endl;
    }
}


// Dijkstra's Algorithm
void Dijkstra(int start)
{
    int dist[V];
    bool visited[V] = {false};

    // Initialize distances
    for (int i = 0; i < V; i++)
    {
        dist[i] = INF;
    }

    // Distance of source from itself is 0
    dist[start] = 0;

    // Visit all vertices
    for (int count = 0; count < V; count++)
    {
        int minDist = INF;
        int u = -1;

        // Find unvisited vertex with minimum distance
        for (int i = 0; i < V; i++)
        {
            if (visited[i] == false && dist[i] < minDist)
            {
                minDist = dist[i];
                u = i;
            }
        }

        // No more reachable vertices
        if (u == -1)
        {
            break;
        }

        visited[u] = true;

        // Check all neighbors of u
        Node* temp = adj[u];

        while (temp != NULL)
        {
            int v = temp->vertex;
            int w = temp->weight;

            if (visited[v] == false &&
                dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
            }

            temp = temp->next;
        }
    }

    // Display shortest distances
    cout << "\nShortest distances from vertex "
         << start << ":\n";

    for (int i = 0; i < V; i++)
    {
        cout << "Vertex " << i << " = ";

        if (dist[i] == INF)
            cout << "Unreachable";
        else
            cout << dist[i];

        cout << endl;
    }
}


int main()
{
    // Create weighted graph
    addEdge(0, 1, 5);
    addEdge(0, 2, 3);
    addEdge(1, 3, 7);
    addEdge(1, 4, 2);
    addEdge(2, 4, 6);
    addEdge(3, 5, 4);
    addEdge(4, 5, 8);

    printList();

    // Find shortest distances from vertex 0
    Dijkstra(0);

    return 0;
}