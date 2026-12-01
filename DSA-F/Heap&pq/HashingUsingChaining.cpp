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

class HashTable
{
public:
    Node **table;
    int size;
    HashTable(int size)
    {
        this->size = size;
        table = new Node *[size];
        for (int i = 0; i < size; i++)
        {
            table[i] = NULL;
        }
    }
    int hashFunc(int key)
    {
        return key % size;
    }
    void insert(int key)
    {
        int idx = hashFunc(key);
        Node *temp = new Node(key);

        temp->next = table[idx];
        table[idx] = temp;
    }

    bool search(int key)
    {
        int idx = hashFunc(key);
        Node *temp = table[idx];
        while (temp != NULL)
        {
            if (temp->val == key)
            {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }
    void deletion(int key)
    {
        int idx = hashFunc(key);
        if (table[idx] == NULL)
        {
            return;
        }
        if (key == table[idx]->val)
        {
            Node *del = table[idx];
            table[idx] = table[idx]->next;
            delete del;
            return;
        }
        else
        {
            Node *temp = table[idx];

            while (temp->next != NULL && temp->next->val != key)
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
    void print()
    {
        for (int i = 0; i < size; i++)
        {
            cout << "index " << i << ": ";
            Node *temp = table[i];
            while (temp != NULL)
            {
                cout << temp->val << "->";
                temp = temp->next;
            }
            cout << "NULL" << endl;
        }
    }
};
int main()
{
    HashTable ht(10);
    ht.insert(12);
    ht.insert(13);
    ht.insert(4);
    ht.insert(5);
    ht.insert(8);
    ht.insert(11);
    ht.insert(10);
    ht.insert(6);
    ht.insert(12);
    ht.insert(11);

    ht.print();
    if (ht.search(4))
    {
        cout << "Found" << endl;
    }
    else
    {
        cout << "Not Found" << endl;
    }

    ht.deletion(12);
    ht.print();
}