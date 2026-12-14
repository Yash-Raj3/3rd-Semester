#include <iostream>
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
class cl
{
public:
    Node *head;
    Node *tail;
    cl()
    {
        head = tail = NULL;
    }
    void insert(int val)
    {
        Node *newNode = new Node(val);
        if (head == NULL)
        {
            head = tail = newNode;
            tail->next = head;
        }
        else
        {
            if (val < head->val)
            {
                newNode->next = head;
                head = newNode;
                tail->next = head;
                return;
            }
            Node *temp = head;
            while (temp->next != head && val > temp->next->val)
            {
                temp = temp->next;
            }
            newNode->next = temp->next;
            temp->next = newNode;
            if (newNode->next == head)
            {
                tail = newNode;
                tail->next = head;
            }
        }
    }
    void remove(int val)
    {
        if (head == NULL)
        {
            return;
        }
        if (val == head->val)
        {
            Node *del = head;
            if (head == tail)
            {
                head = tail = NULL;
            }
            else
            {
                head = head->next;
                tail->next = head;
            }

            delete del;
            return;
        }
        else
        {
            Node *temp = head;
            while (temp->next != head && temp->next->val != val)
            {
                temp = temp->next;
            }
            if (temp->next == head)
            {
                return;
            }
            Node *del = temp->next;
            temp->next = del->next;
            if (del->next == head)
            {
                tail = temp;
            }
            delete del;
        }
    }
    void print()
    {
        Node *temp = head;
        do
        {
            cout << temp->val << " ";
            temp = temp->next;
        } while (temp != head);
        cout << endl;
    }
};

int main()
{
    cl c;
    c.insert(10);
    c.insert(12);
    c.insert(4);
    c.insert(0);

    c.print();
    c.remove(4);
    c.remove(12);
    c.remove(0);
    c.remove(10);
    c.print();
}