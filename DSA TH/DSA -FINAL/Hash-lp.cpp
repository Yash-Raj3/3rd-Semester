#include <iostream>
using namespace std;

class HashTable
{
public:
    int *arr;
    int cap;
    HashTable(int c)
    {
        cap = c;
        arr = new int[cap];
        for (int i = 0; i < cap; i++)
        {
            arr[i] = -1;
        }
    }
    ~HashTable()
    {
        delete[] arr;
    }
    int hashF(int val)
    {
        return val % cap;
    }
    void insert(int val)
    {
        int idx = hashF(val);
        int s = idx;
        while (arr[idx] != -1 && arr[idx] != -2)
        {
            idx = (idx + 1) % cap;
            if (idx == s)
            {
                return;
            }
        }
        arr[idx] = val;
    }

    void remove(int val)
    {
        int idx = hashF(val);
        int s = idx;
        while (arr[idx] != -1)
        {
            if (arr[idx] == val)
            {
                arr[idx] == -2;
                return;
            }
            idx = (idx + 1) % cap;
            if (idx == s)
            {
                return;
            }
        }
    }
    bool search(int v)
    {
        int idx = hashF(v);
        int s = idx;
        while (arr[idx] != -1 && arr[idx] != -2)
        {
            if (arr[idx] == v)
            {
                return true;
            }
            idx = (idx + 1) % cap;
            if (idx == s)
            {
                return;
            }
        }
    }
    void print()
    {
        for (int i = 0; i < cap; i++)
        {
            if (arr[i] != -1 && arr[i] != -2)
            {
                cout << i << " " << arr[i] << endl;
            }
        }
    }
};
int main()
{
    HashTable ht(10);
    ht.insert(10);
    ht.insert(30);
    ht.insert(4);
    ht.insert(1);
    ht.insert(3);
    ht.insert(2);
    ht.insert(20);
    ht.print();
}
