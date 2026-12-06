#include <iostream>
using namespace std;
#include <queue>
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
    Node **list;
    int V;

public:
    Graph(int V)
    {
        this->V = V;
        list = new Node *[V];
        for (int i = 0; i < V; i++)
        {
            list[i] = NULL;
        }
    }

    void insert(int u, int v)
    {
        Node *newNode = new Node(v);
        if (list[u] == NULL || v < list[u]->val)
        {
            newNode->next = list[u];
            list[u] = newNode;
            return;
        }

        // Case 2: Find the node right before the insertion point
        Node *curr = list[u];
        while (curr->next != NULL && curr->next->val < v)
        {
            curr = curr->next;
        }

        newNode->next = curr->next;
        curr->next = newNode;
    }
    void addEdge(int u, int v)
    {
        insert(u, v);
        insert(v, u);
    }

    void display()
    {
        for (int i = 0; i < V; i++)
        {
            Node *temp = list[i];
            cout << "Vertex " << i << ": ";
            while (temp != NULL)
            {
                cout << temp->val << " ";
                temp = temp->next;
            }
            cout << endl;
        }
    }
    // void SortList()
    // {

    //     for (int i = 0; i < V; i++)
    //     {
    //         Node *temp = list[i];
    //         while (temp != NULL)
    //         {

    //         }
    //     }
    // }
    void BFS(int start, int dest)
    {
        bool *visited = new bool[V];
        int *parent = new int[V];
        int *dist = new int[V];
        for (int i = 0; i < V; i++)
        {
            visited[i] = false;
            dist[i] = -1;
            parent[i] = -1;
        }
        queue<int> q;
        q.push(start);
        visited[start] = true;
        dist[start] = 0;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            cout << u << " ";
            Node *v = list[u];
            while (v != NULL)
            {
                if (!visited[v->val])
                {
                    visited[v->val] = true;
                    parent[v->val] = u;
                    dist[v->val] = dist[u] + 1;
                    q.push(v->val);
                }
                v = v->next;
            }
        }
        if (!visited[dest])
        {
            cout << "not reachable";
            return;
        }
        int path[100];
        int count = 0;
        int curr = dest;
        while (curr != -1)
        {
            path[count++] = curr;
            curr = parent[curr];
        }
        cout << "Shortest route: ";

        for (int i = count - 1; i > 0; i--)
        {
            cout << path[i] << "->";
        }
        cout << path[0] << endl;
        cout << "Minimun Roads: " << dist[dest];
        delete[] parent;
        delete[] dist;
        delete[] visited;
    }
    ~Graph()
    {
        for (int i = 0; i < V; i++)
        {
            Node *temp = list[i];

            while (temp != NULL)
            {
                Node *del = temp;
                temp = temp->next;
                delete del;
            }
        }
        delete[] list;
    }
};
int main()
{
    int V, e;
    cout << "Enter V and E: ";
    cin >> V >> e;
    Graph g(V);

    for (int i = 0; i < e; i++)
    {
        int u, v;
        cout << "Enter U and V: ";
        cin >> u >> v;
        g.addEdge(u, v);
    }
    int start, dest;

    cout << "Enter source and destination: ";
    cin >> start >> dest;

    g.BFS(start, dest);
}
