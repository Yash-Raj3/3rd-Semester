#include <iostream>
using namespace std;
#include <queue>

class Graph
{
    int **arr;
    int V;

public:
    Graph(int V)
    {
        this->V = V;
        for (int i = 0; i < V; i++)
        {
            for (int j = 0; j < V; j++)
                arr[i][j] = 0;
        }
    }

    void addEdge(int u, int v)
    {
        arr[u][v] = 1;
        arr[v][u] = 1;
    }
    void dfsH(int u, bool *visited, int &size)
    {
        visited[u] = true;
        cout << u << " ";
        size++;
        for (int i = 0; i < V; i++)
        {
            if (!visited[i] && arr[u][i] == 1)
            {
                dfsH(arr[u][i], visited, size);
            }
        }
    }
    void ConnectedComps()
    {
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
        {
            visited[i] = false;
        }
        int count = 0;
        int lSize = 0;
        int lZone = 0;

        for (int i = 0; i < V; i++)
        {
            if (!visited[i])
            {
                count++;
                int size = 0;

                dfsH(i, visited, size);
                cout << endl;
                if (size > lSize)
                {
                    lSize = size;
                    lZone = count;
                }
            }
        }
    }
    // void dfs(int start)
    // {
    //     bool *visited = new bool[V];
    //     for (int i = 0; i < V; i++)
    //     {
    //         visited[i] = false;
    //     }
    //     dfsH(start, visited);
    //     delete[] visited;
    // }
};