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
    int mindist(int *dist, bool *visited)
    {
        int min = infinity;
        int index = -1;
        for (int i = 0; i < V; i++)
        {
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                index = i;
            }
        }
        return index;
    }
    void dij(int src)
    {
        int *dist = new int[V];
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
        {
            dist[i] = infinity;
            visited[i] = false;
        }
        dist[src] = 0;
        for (int i = 0; i < V - 1; i++)
        {
            int u = mindist(dist, visited);
            if (u == -1)
            {
                break;
            }
            visited[u] = true;

            for (int v = 0; v < V; v++)
            {
                if (!visited[v] && arr[u][v] != 0 && arr[u][v] + dist[u] < dist[v])
                {
                    dist[v] = arr[u][v] + dist[u];
                }
            }
        }
        cout << "Vertex Distance From " << src << endl;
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