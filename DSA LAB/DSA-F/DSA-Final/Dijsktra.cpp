#include <iostream>
using namespace std;

const int infinity = 1000000000;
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
        arr[v][u] = w;
    }
    int minidx(int *dist, bool *visited)
    {
        int idx = -1;
        int min = infinity;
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
    void dij(int start)
    {
        int *dist = new int[V];
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
        {
            visited[i] = false;
            dist[i] = infinity;
        }
        dist[start] = 0;
        for (int i = 0; i < V - 1; i++)
        {
            int u = minidx(dist, visited);
            if (u == -1)
            {
                break;
            }
            visited[u] = true;
            for (int v = 0; v < V; v++)
            {
                if (!visited[v] && arr[u][v] != 0 && arr[u][v] + dist[u] < dist[v])
                {
                    dist[v] = arr[u][v];
                }
            }
        }
        cout << "Vertex Distance From " << start << endl;
        for (int i = 0; i < V; i++)
        {
            cout << " " << i << " " << dist[i] << endl;
        }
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
    g.dij(0);
}
