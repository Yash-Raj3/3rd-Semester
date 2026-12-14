#include <iostream>
using namespace std;

class Node
{
public:
    Node *next;
    int val;
    Node(int val)
    {
        this->val = val;
        next = NULL;
    }
};

class LL
{
public:
    Node *head;
    Node *tail;
    LL()
    {
        head = tail = NULL;
    }
    void insert(int val)
    {
        Node *newNode = new Node(val);
        if (head == NULL)
        {
            head = tail = newNode;
        }
        else
        {
            if (val <= head->val)
            {
                newNode->next = head;
                head = newNode;
                return;
            }
            Node *temp = head;

            while (temp->next != NULL && val > temp->next->val)
            {
                temp = temp->next;
            }
            newNode->next = temp->next;
            temp->next = newNode;
            if (newNode->next == NULL)
            {
                tail = newNode;
            }
        }
    }
    void reverse()
    {
        Node *curr = head;
        Node *pre = NULL;
        Node *next = NULL;
        while (curr != NULL)
        {
            next = curr->next;
            curr->next = pre;
            pre = curr;
            curr = next;
        }
        head = pre;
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
            head = head->next;
            delete del;
            return;
        }
        Node *temp = head;
        while (temp->next != NULL && val != temp->next->val)
        {
            temp = temp->next;
        }
        if (temp == NULL)
        {
            return;
        }
        Node *del = temp->next;
        if (del == tail)
        {
            tail = temp;
        }
        temp->next = del->next;
        delete del;
    }
    void print()
    {
        if (head == NULL)
        {
            return;
        }
        Node *temp = head;
        while (temp != NULL)
        {
            cout << temp->val << " ";
            temp = temp->next;
        }
        cout << endl;
    }
    Node *midle()
    {
        Node *slow = head;
        Node *fast = head;
        while (fast != NULL && fast->next != NULL)
        {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }
};
int main()
{
    LL l;
    l.insert(10);
    l.insert(20);
    l.insert(50);
    l.insert(40);
    l.print();
    l.reverse();
    l.print();
    Node *m = l.midle();
    cout << "Middle: " << m->val << endl;
    l.remove(40);
    l.print();
}