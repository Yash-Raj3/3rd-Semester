#include <iostream>
#include <list>
#include <queue>

using namespace std;
class Node
{
public:
    Node *next;
    int val;
    Node(int v)
    {
        val = v;
        next = NULL;
    }
};

class Graph
{
    int V;
    list<int> *l;
    int **arr;
    Node **li;

public:
    Graph(int v)
    {
        V = v;
        l = new list<int>[V];
        arr = new int *[V];
        li = new Node *[V];
        for (int i = 0; i < V; i++)
        {
            li[i] = NULL;
        }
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
        delete[] l;
        for (int i = 0; i < V; i++)
        {
            delete[] arr[i];
        }
        delete[] arr;
        for (int i = 0; i < V; i++)
        {
            Node *temp = li[i];

            while (temp != NULL)
            {
                Node *del = temp;
                temp = temp->next;
                delete del;
            }
        }

        delete[] li;
    }
    void insert(int u, int v)
    {
        Node *newNode = new Node(v);
        newNode->next = li[u];
        li[u] = newNode;
    }
    void addEdge(int u, int v)
    {
        insert(u, v);
        insert(v, u);
        arr[u][v] = 1;
        arr[v][u] = 1;
        l[u].push_back(v);
        l[v].push_back(u);
    }
    void printlist()
    {
        for (int i = 0; i < V; i++)
        {
            cout << i << ": ";
            for (int n : l[i])
            {
                cout << n << " ";
            }
            cout << endl;
        }
        cout << endl;

        for (int i = 0; i < V; i++)
        {
            cout << i << ": ";
            Node *temp = li[i];
            while (temp != NULL)
            {
                cout << temp->val << " ";
                temp = temp->next;
            }

            cout << endl;
        }
        cout << endl;
    }
    void printmatrix()
    {
        for (int i = 0; i < V; i++)
        {
            for (int j = 0; j < V; j++)
            {
                cout << arr[i][j] << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
    void bfs(int start)
    {
        queue<int> q;
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
        {
            visited[i] = false;
        }
        q.push(start);
        visited[start] = true;

        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            cout << u << " ";

            Node *v = li[u];
            while (v != NULL)
            {
                if (!visited[v->val])
                {
                    visited[v->val] = true;
                    q.push(v->val);
                }
                v = v->next;
            }
        }
        cout << endl;

        delete[] visited;
    }
    void dfshelper(int u, bool *visited)
    {
        cout << u << " ";
        visited[u] = true;
        Node *v = li[u];
        while (v != NULL)
        {
            if (!visited[v->val])
            {
                dfshelper(v->val, visited);
            }
            v = v->next;
        }
    }
    void dfs(int start)
    {
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
        {
            visited[i] = false;
        }
        dfshelper(start, visited);
        delete[] visited;
    }
    bool detectCdfsHelper(int u, int par, bool *visited)
    {
        visited[u] = true;
        Node *v = li[u];
        while (v != NULL)
        {
            if (!visited[v->val])
            {
                if (detectCdfsHelper(v->val, u, visited))
                {
                    return true;
                }
            }
            else if (v->val != par)
            {
                return true;
            }
            v = v->next;
        }
        return false;
    }

    bool detectCycledfs(int start)
    {
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
        {
            visited[i] = false;
        }
        for (int i = 0; i < V; i++)
        {
            if (!visited[i])
            {
                if (detectCdfsHelper(i, -1, visited))
                {
                    delete[] visited;
                    return true;
                }
            }
        }

        delete[] visited;
        return false;
        
    }
};

int main()
{
    Graph g(4);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 2);
    g.addEdge(2, 3);

    g.printlist();
    g.printmatrix();
    g.bfs(0);
    g.dfs(0);

    Graph g2(3);
    g2.addEdge(0, 1);
    g2.addEdge(1, 2);
    g2.addEdge(0, 2);
    cout << endl;
    if (g.detectCycledfs(0))
    {
        cout << "Cycle" << endl;
    }
    else
    {
        cout << "No Cycle" << endl;
    }
}