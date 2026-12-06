#include <iostream>
using namespace std;
class HashTable
{

public:
    int *arr;
    int size;

    HashTable(int size)
    {
        this->size = size;
        arr = new int[size];
        for (int i = 0; i < size; i++)
        {
            arr[i] = -1;
        }
    }
    ~HashTable()
    {
        delete[] arr;
    }

    int hashFunc(int key)
    {
        return key % size;
    }
    void insert(int key)
    {
        int idx = hashFunc(key);
        int start = idx;
        while (arr[idx] != -1 && arr[idx] != -2)
        {
            idx = (idx + 1) % size;

            if (idx == start)
            {
                return;
            }
        }
        arr[idx] = key;
    }
    bool search(int key)
    {
        int idx = hashFunc(key);
        int start = idx;
        while (arr[idx] != -1)
        {
            if (arr[idx] == key)
            {
                return true;
            }
            idx = (idx + 1) % size;
            if (idx == start)
            {
                break;
            }
        }
        return false;
    }

    void deletion(int key)
    {
        int idx = hashFunc(key);
        int start = idx;
        while (arr[idx] != -1)
        {
            if (arr[idx] == key)
            {
                arr[idx] = -2;
                return;
            }
            idx = (idx + 1) % size;
            if (idx == start)
            {
                return;
            }
        }
    }
    void display()
    {
        for (int i = 0; i < size; i++)
        {
            if (arr[i] != -1 && arr[i] != -2)
            {
                cout << "index " << i << ": " << arr[i] << endl;
            }
        }
    }
};
int main()
{
    HashTable ht(10);
    ht.insert(4);
    ht.insert(12);
    ht.insert(6);
    ht.insert(5);
    ht.insert(10);
    ht.insert(13);
    ht.insert(2);

    ht.display();
    if (ht.search(2))
    {
        cout << "Found" << endl;
    }
    else
    {
        cout << "Not Found!" << endl;
    }
    ht.deletion(2);
    ht.display();
}
