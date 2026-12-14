#include <iostream>
using namespace std;
class Edge
{
public:
    int u, v, w;
};
int findSet(int *p, int x)
{
    while (p[x] != x)
    {
        x = p[x];
    }
    return x;
}
void sortEdges(Edge (&e)[9], int V, int E)
{
    for (int i = 0; i < E - 1; i++)
    {
        for (int j = 0; j < E - i - 1; j++)
        {
            if (e[j].w > e[j + 1].w)
            {
                swap(e[j], e[j + 1]);
            }
        }
    }
}
void Kruskal(Edge (&e)[9], int V, int E)
{
    sortEdges(e, V, E);
    int *p = new int[V];
    for (int i = 0; i < V; i++)
    {
        p[i] = i;
    }
    int t = 0;
    int c = 0;
    for (int i = 0; i < E && c < V - 1; i++)
    {
        int a = findSet(p, e[i].u);
        int b = findSet(p, e[i].v);
        if (a != b)
        {
            cout << e[i].u << "-" << e[i].v << " " << e[i].w << endl;
            t += e[i].w;
            p[a] = b;
            c++;
        }
    }
    cout << t << endl;
}
int main()
{
    int V = 6;
    int E = 9;
    Edge edges[9] = {
        {0, 1, 4}, {0, 2, 2}, {1, 2, 1}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}};
    Kruskal(edges, V, E);
}
