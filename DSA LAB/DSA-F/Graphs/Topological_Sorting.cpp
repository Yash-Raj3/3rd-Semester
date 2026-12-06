#include <iostream>
#include <queue>
#include <stack>
using namespace std;
class Node
{
public:
    int val;
    Node *next;
    Node(int v)
    {
        val = v;
        next = NULL;
    }
};

class Graph
{
public:
    int V;
    Node **l;
    int **arr;
    Graph(int v)
    {
        V = v;
        l = new Node *[V];
        for (int i = 0; i < V; i++)
        {
            l[i] = NULL;
        }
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
            Node *temp = l[i];

            while (temp != NULL)
            {
                Node *del = temp;
                temp = temp->next;
                delete del;
            }
        }
        delete[] l;
        for (int j = 0; j < V; j++)
        {
            delete[] arr[j];
        }
        delete[] arr;
    }
    void insert(int u, int v)
    {
        Node *newNode = new Node(v);
        newNode->next = l[u];
        l[u] = newNode;
    }
    void addEdge(int u, int v)
    {
        arr[u][v] = 1;
        insert(u, v);
    }
    void topological()
    {
        int *indegree = new int[V];
        for (int i = 0; i < V; i++)
        {
            indegree[i] = 0;
        }
        for (int i = 0; i < V; i++)
        {
            Node *temp = l[i];
            while (temp != NULL)
            {
                indegree[temp->val]++;

                temp = temp->next;
            }
        }
        queue<int> q;
        for (int i = 0; i < V; i++)
        {
            if (indegree[i] == 0)
            {
                q.push(i);
            }
        }
        int count = 0;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            cout << u << " ";
            count++;
            for (int v = 0; v < V; v++)
            {
                if (arr[u][v] == 1)
                {
                    indegree[v]--;
                    if (indegree[v] == 0)
                    {
                        q.push(v);
                    }
                }
            }
        }
        cout << endl;
        if (count != V)
        {
            cout << "Cycle Detected!" << endl;
        }
    }
    void topologicaldfsHelper(int u, bool *visited, stack<int> &s)
    {
        visited[u] = true;
        Node *v = l[u];
        while (v != NULL)
        {
            if (!visited[v->val])
            {
                topologicaldfsHelper(v->val, visited, s);
            }
            v = v->next;
        }
        s.push(u);
    }
    void topologicaldfs()
    {
        bool *visited = new bool[V];
        for (int i = 0; i < V; i++)
        {
            visited[i] = false;
        }
        stack<int> s;
        for (int i = 0; i < V; i++)
        {
            if (!visited[i])
            {
                topologicaldfsHelper(i, visited, s);
            }
        }

        while (!s.empty())
        {
            cout << s.top() << " ";
            s.pop();
        }
        cout << endl;
        delete[] visited;
    }
};
int main()
{
    Graph g(6);
    g.addEdge(5, 2);
    g.addEdge(5, 0);
    g.addEdge(4, 0);
    g.addEdge(4, 1);
    g.addEdge(2, 3);
    g.addEdge(3, 1);
    g.topological();

    g.topologicaldfs();
}