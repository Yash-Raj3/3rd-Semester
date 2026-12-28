#include <iostream>
using namespace std;

#define V 7
#define INF 99999

int graph[V][V] =
    {
        {0, 2, 4, 1, 0, 0, 0},
        {2, 0, 0, 3, 10, 0, 0},
        {4, 0, 0, 2, 0, 5, 0},
        {1, 3, 2, 0, 7, 8, 4},
        {0, 10, 0, 7, 0, 0, 6},
        {0, 0, 5, 8, 0, 0, 1},
        {0, 0, 0, 4, 6, 1, 0}};

int minimum(int dist[], bool visited[])
{
    int min = INF;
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

void dijkstra()
{
    int dist[V];
    int parent[V];
    bool visited[V] = {false};

    for (int i = 0; i < V; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[0] = 0;

    for (int i = 0; i < V; i++)
    {
        int u = minimum(dist, visited);

        if (u == -1)
            break;

        visited[u] = true;

        for (int j = 0; j < V; j++)
        {
            if (graph[u][j] != 0 && !visited[j])
            {
                if (dist[u] + graph[u][j] < dist[j])
                {
                    dist[j] = dist[u] + graph[u][j];
                    parent[j] = u;
                }
            }
        }

        cout << "\nIteration " << i + 1 << endl;

        for (int j = 0; j < V; j++)
        {
            cout << j + 1 << ": " << dist[j] << endl;
        }
    }

    cout << "\nFinal Distances\n";

    for (int i = 0; i < V; i++)
    {
        cout << i + 1 << " = " << dist[i]
             << " Parent = " << parent[i] + 1 << endl;
    }
}

void prim()
{
    int key[V];
    int parent[V];
    bool mst[V] = {false};

    for (int i = 0; i < V; i++)
    {
        key[i] = INF;
        parent[i] = -1;
    }

    key[0] = 0;

    int total = 0;

    for (int i = 0; i < V; i++)
    {
        int u = -1;
        int min = INF;

        for (int j = 0; j < V; j++)
        {
            if (!mst[j] && key[j] < min)
            {
                min = key[j];
                u = j;
            }
        }

        if (u == -1)
            break;

        mst[u] = true;

        if (parent[u] != -1)
        {
            cout << parent[u] + 1 << " - "
                 << u + 1 << " Weight: "
                 << key[u] << endl;

            total += key[u];
        }

        for (int j = 0; j < V; j++)
        {
            if (graph[u][j] != 0 && !mst[j] &&
                graph[u][j] < key[j])
            {
                key[j] = graph[u][j];
                parent[j] = u;
            }
        }
    }

    cout << "MST Cost: " << total << endl;
}

int findParent(int parent[], int x)
{
    if (parent[x] == x)
        return x;

    return findParent(parent, parent[x]);
}

void kruskal()
{
    int edges[20][3];
    int count = 0;

    for (int i = 0; i < V; i++)
    {
        for (int j = i + 1; j < V; j++)
        {
            if (graph[i][j] != 0)
            {
                edges[count][0] = graph[i][j];
                edges[count][1] = i;
                edges[count][2] = j;

                count++;
            }
        }
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (edges[j][0] > edges[j + 1][0])
            {
                for (int k = 0; k < 3; k++)
                {
                    int t = edges[j][k];
                    edges[j][k] = edges[j + 1][k];
                    edges[j + 1][k] = t;
                }
            }
        }
    }

    int parent[V];

    for (int i = 0; i < V; i++)
        parent[i] = i;

    int total = 0;
    int selected = 0;

    for (int i = 0; i < count && selected < V - 1; i++)
    {
        int u = edges[i][1];
        int v = edges[i][2];

        int p1 = findParent(parent, u);
        int p2 = findParent(parent, v);

        cout << u + 1 << "-" << v + 1
             << " Weight: " << edges[i][0];

        if (p1 != p2)
        {
            parent[p1] = p2;

            cout << " Selected\n";

            total += edges[i][0];
            selected++;
        }
        else
        {
            cout << " Rejected\n";
        }
    }

    cout << "MST Cost: " << total << endl;
}

int main()
{
    cout << "\nDIJKSTRA\n";
    dijkstra();

    cout << "\nPRIM\n";
    prim();

    cout << "\nKRUSKAL\n";
    kruskal();

    return 0;
}