#include <iostream>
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
class Hash
{
public:
    Node **arr;
    int cap;
    Hash(int c)
    {
        cap = c;
        arr = new Node *[cap];
        for (int i = 0; i < cap; i++)
        {
            arr[i] = NULL;
        }
    }
    ~Hash()
    {
        for (int i = 0; i < cap; i++)
        {
            Node *temp = arr[i];
            while (temp != NULL)
            {
                Node *del = temp;
                temp = temp->next;
                delete del;
            }
            arr[i] = NULL;
        }
        delete[] arr;
    }
    int hashF(int val)
    {
        return val % cap;
    }
    void insert(int val)
    {
        Node *newNode = new Node(val);
        int idx = hashF(val);
        newNode->next = arr[idx];
        arr[idx] = newNode;
    }
    void remove(int val)
    {
        int idx = hashF(val);
        if (arr[idx] == NULL)
        {
            return;
        }
        if (arr[idx]->val == val)
        {
            Node *del = arr[idx];
            arr[idx] = arr[idx]->next;
            delete del;
        }
        else
        {
            Node *temp = arr[idx];
            while (temp->next != NULL && temp->next->val != val)
            {
                temp = temp->next;
            }
            if (temp == NULL)
            {
                return;
            }
            Node *del = temp->next;
            temp->next = del->next;
            delete del;
        }
    }
    bool Search(int val)
    {
        int idx = hashF(val);

        if (arr[idx] == NULL)
        {
            return false;
        }
        Node *temp = arr[idx];
        while (temp != NULL)
        {
            if (temp->val == val)
            {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }
    void print()
    {
        for (int i = 0; i < cap; i++)
        {

            if (arr[i] != NULL)
            {
                cout << i << ": ";
                Node *temp = arr[i];
                while (temp != NULL)
                {
                    cout << temp->val << " ";
                    temp = temp->next;
                }
            }
            cout << endl;
        }
    }
};
int main()
{
    Hash h(10);
    int arr[] = {3, 5, 6, 7, 8, 12, 21, 22};
    for (int i = 0; i < (sizeof(arr) / sizeof(arr[0])); i++)
    {
        h.insert(arr[i]);
    }
    h.print();
}
