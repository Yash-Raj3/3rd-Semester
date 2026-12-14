#include <iostream>
using namespace std;
const int inf = 9999;
class Graph
{
public:
    int V;
    int **arr;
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
            delete[] arr[i];

        delete[] arr;
    }
    void insert(int u, int v, int w)
    {
        arr[u][v] = w;
        arr[v][u] = w;
    }
    void bfs(int start)
    {
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
            visited[i] = false;

        int queue[100];
        int rear = 0;
        int front = 0;
        queue[rear++] = start;
        visited[start] = true;
        while (front < rear)
        {
            int curr = queue[front++];
            cout << curr << " ";
            for (int i = 0; i < V; i++)
            {
                if (arr[curr][i] != 0 && !visited[i])
                {
                    visited[i] = true;
                    queue[rear++] = arr[curr][i];
                }
            }
        }
    }
    void dfsHelp(int u, bool *visited)
    {
        visited[u] = true;
        cout << u << " ";
        for (int i = 0; i < V; i++)
        {
            if (arr[u][i] != 0 && !visited[i])
            {
                dfsHelp(i, visited);
            }
        }
    }
    void dfs(int start)
    {
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
            visited[i] = false;

        dfsHelp(start, visited);

        delete[] visited;
    }
    bool cdetectHelp(int u, int p, bool *visited)
    {
        visited[u] = true;
        for (int i = 0; i < V; i++)
        {

            if (arr[u][i] != 0 && !visited[i])
            {
                if (cdetectHelp(i, u, visited))
                {
                    return true;
                }
            }
            else if (i != p)
            {
                return true;
            }
        }
        return false;
    }
    bool cDetect()
    {
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
            visited[i] = false;

        for (int i = 0; i < V; i++)
        {
            if (!visited[i])
            {
                if (cdetectHelp(i, -1, visited))
                {
                    delete[] visited;
                    return true;
                }
            }
        }

        delete[] visited;
        return false;
    }

    void topoHelp(int u, bool *visited, int (&stack)[100], int &top)
    {
        visited[u] = true;
        for (int i = 0; i < V; i++)
        {
            if (arr[u][i] != 0 && !visited[i])
            {
                topoHelp(i, visited, stack, top);
            }
        }
        stack[top++] = u;
    }
    void topo()
    {
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
            visited[i] = false;

        int stack[100];
        int top = 0;
        for (int i = 0; i < V; i++)
        {
            if (!visited[i])
            {
                topoHelp(i, visited, stack, top);
            }
        }
        while (top > 0)
        {
            cout << stack[--top] << " ";
        }
        cout << endl;
        delete[] visited;
    }
    int minidx(int *dist, bool *visited)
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

    void dij(int start)
    {
        int *dist = new int[V];
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
        {
            visited[i] = false;
            dist[i] = inf;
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
                    dist[v] = arr[u][v] + dist[u];
                }
            }
        }

        delete[] dist;
        delete[] visited;
    }
    void prims()
    {
        int *key = new int[V];
        int *p = new int[V];

        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
        {
            visited[i] = false;
            key[i] = inf;
            p[i] = -1;
        }
        key[0] = 0;
        for (int i = 0; i < V - 1; i++)
        {
            int u = -1;
            for (int v = 0; v < V; v++)
            {
                if (!visited[v] && (u == -1 || key[v] < key[u]))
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
    }
    void kruskal()
    {
    }
};