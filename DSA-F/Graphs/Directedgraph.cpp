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

    // Directed Edge
    void addEdge(int u, int v)
    {
        insert(u, v);

        arr[u][v] = 1;
        l[u].push_back(v);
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

    // BFS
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

    // DFS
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

        cout << endl;

        delete[] visited;
    }

    // Directed Cycle Detection
    bool detectCdfsHelper(int u, bool *visited, bool *recStack)
    {
        visited[u] = true;
        recStack[u] = true;

        Node *v = li[u];

        while (v != NULL)
        {
            if (!visited[v->val])
            {
                if (detectCdfsHelper(v->val, visited, recStack))
                {
                    return true;
                }
            }
            else if (recStack[v->val])
            {
                return true;
            }

            v = v->next;
        }

        recStack[u] = false;

        return false;
    }

    bool detectCycledfs()
    {
        bool *visited = new bool[V];
        bool *recStack = new bool[V];

        for (int i = 0; i < V; i++)
        {
            visited[i] = false;
            recStack[i] = false;
        }

        for (int i = 0; i < V; i++)
        {
            if (!visited[i])
            {
                if (detectCdfsHelper(i, visited, recStack))
                {
                    delete[] visited;
                    delete[] recStack;

                    return true;
                }
            }
        }

        delete[] visited;
        delete[] recStack;

        return false;
    }
};

int main()
{
    Graph g(4);

    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 0);
    g.addEdge(2, 3);

    cout << "Adjacency List:" << endl;
    g.printlist();

    cout << "Adjacency Matrix:" << endl;
    g.printmatrix();

    cout << "BFS: ";
    g.bfs(0);

    cout << "DFS: ";
    g.dfs(0);

    if (g.detectCycledfs())
    {
        cout << "Cycle Detected" << endl;
    }
    else
    {
        cout << "No Cycle" << endl;
    }

    return 0;
}