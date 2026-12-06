#include <iostream>
using namespace std;
const int inf = 1000000000;

class Graph
{
public:
    int **arr;
    int V;
    Graph(int v)
    {
        V = v;
        arr = new int *[V];
        for (int i = 0; i < V; i++)
        {
            arr[i] = new int[V];
            for (int j = 0; j < V; j++)
            {
                arr[i][j] = 0;
            }
        }
    }
    ~Graph()
    {
        for (int i = 0; i < V; i++)
        {
            delete[] arr[i];
        }
        delete[] arr;
    }
    void addEdge(int u, int v, int w)
    {
        arr[u][v] = w;
        arr[v][u] = w;
    }
    void prims(int start)
    {
        int *key = new int[V];
        int *p = new int[V];
        bool *visited = new bool[V];

        for (int i = 0; i < V; i++)
        {
            key[i] = inf;
            p[i] = -1;
            visited[i] = false;
        }
        key[start] = 0;
        for (int i = 0; i < V - 1; i++)
        {
            int u = -1;
            for (int v = 0; v < V; v++)
            {
                if (!visited[v] && key[v] < key[u])
                {
                    u = v;
                }
            }
            visited[u] = true;
            for (int v = 0; v < V; v++)
            {
                if (!visited[v] && arr[u][v] != 0 && arr[u][v] < key[v])
                {
                    key[v] = arr[u][v];
                    p[v] = u;
                }
            }
        }
        cout << "Edge    Weights" << endl;
        int total = 0;
        for (int i = 1; i < V; i++)
        {
            cout << p[i] << "-" << i << "       " << arr[i][p[i]] << endl;
            total += arr[i][p[i]];
        }
        cout << "Total Weight: " << total << endl;
    }
};
int main()
{
    Graph g(6);
    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 2);
    g.addEdge(1, 2, 1);
    g.addEdge(1, 3, 5);
    g.addEdge(2, 3, 8);
    g.addEdge(2, 4, 10);
    g.addEdge(3, 4, 2);
    g.addEdge(3, 5, 6);
    g.addEdge(4, 5, 3);

    g.prims(0);
}