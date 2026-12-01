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
    void addEdge(int u, int v, int w)
    {
        arr[u][v] = w;
    }
    int minIdx(int *dist, bool *visited)
    {
        int min = inf;
        int idx = -1;
        for (int i = 0; i < V; i++)
        {
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                idx = i;
            }
        }
        return idx;
    }
    void dij(int src)
    {
        int *dist = new int[V];
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
        {
            dist[i] = inf;
            visited[i] = false;
        }
        dist[src] = 0;

        for (int i = 0; i < V - 1; i++)
        {
            int u = minIdx(dist, visited);
            if (u == -1)
            {
                break;
            }
            visited[u] = true;
            for (int v = 0; v < V; v++)
            {
                if (!visited[v] && arr[u][v] != 0 && dist[u] + arr[u][v] < dist[v])
                {
                    dist[v] = dist[u] + arr[u][v];
                }
            }
        }

        cout << "Vertex Distance from " << src << endl;
        for (int i = 0; i < V; i++)
        {
            cout << " " << i << " " << dist[i] << endl;
        }
    }
};
int main()
{
    Graph g(4);

    g.addEdge(0, 1, 5);
    g.addEdge(0, 2, 2);
    g.addEdge(2, 1, 1);
    g.addEdge(1, 3, 3);
    g.addEdge(2, 3, 8);

    g.dij(0);
}