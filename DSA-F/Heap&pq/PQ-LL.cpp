#include <iostream>
using namespace std;
class Node
{
public:
    int val;
    int priority;
    Node *next;
    Node(int v, int p)
    {
        val = v;
        priority = p;
        next = NULL;
    }
};
class PQ
{
public:
    Node *front;

    PQ()
    {
        front = NULL;
    }
    void insert(int val, int p)
    {
        Node *newNode = new Node(val, p);
        if (front == NULL)
        {
            front = newNode;
            return;
        }
        if (p >= front->priority)
        {
            newNode->next = front;
            front = newNode;
        }
        else
        {
            Node *temp = front;
            while (temp->next != NULL && temp->next->priority >= p)
            {
                temp = temp->next;
            }
            if (temp == NULL)
            {
                return;
            }
            newNode->next = temp->next;
            temp->next = newNode;
        }
    }
    int peek()
    {
        if (!front)
        {
            return -1;
        }
        return front->val;
    }
    void deletion()
    {
        if (front == NULL)
        {
            return;
        }
        Node *temp = front;
        front = front->next;
        delete temp;
    }
    void print()
    {
        if (front == NULL)
        {
            return;
        }
        Node *temp = front;
        while (temp->next != NULL)
        {
            cout << temp->val << "->";
            temp = temp->next;
        }
        cout << temp->val;
        cout << endl;
    }
};
int main()
{
    PQ pq;
    pq.insert(10, 2);
    pq.insert(20, 5);
    pq.insert(30, 1);
    pq.insert(40, 5);
    pq.insert(50, 3);
    pq.print();
    cout << "Peek: " << pq.peek();
    cout << endl;
    pq.deletion();
    pq.print();
}