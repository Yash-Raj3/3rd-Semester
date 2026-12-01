#include <iostream>
using namespace std;

class HashTable
{
    bool isPrime(int n)
    {
        if (n < 2)
        {
            return false;
        }
        for (int i = 2; i * i <= n; i++)
        {
            if (n % i == 0)
            {
                return false;
            }
        }
        return true;
    }
    int nextprime(int n)
    {
        while (!isPrime(n))
        {
            n++;
        }
        return n;
    }

public:
    int *arr;
    int size;
    HashTable(int n)
    {
        this->size = nextprime(n);
        arr = new int[size];
        for (int i = 0; i < size; i++)
        {
            arr[i] = -1;
        }
    }
    int hashFunc1(int key)
    {
        return key % size;
    }
    int hashFunc2(int key)
    {
        return (7 - (key % 7));
    }
    void insert(int key)
    {
        int idx1 = hashFunc1(key);
        int idx2 = hashFunc2(key);

        for (int i = 0; i < size; i++)
        {
            int newIdx = (idx1 + i * idx2) % size;
            if (arr[newIdx] == -1 || arr[newIdx] == -2)
            {
                arr[newIdx] = key;
                return;
            }
        }
        cout << "Insertion failed for " << key << endl;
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
    bool search(int key)
    {
        int idx1 = hashFunc1(key);
        int idx2 = hashFunc2(key);

        for (int i = 0; i < size; i++)
        {
            int newidx = (idx1 + i * idx2) % size;
            if (arr[newidx] == -1)
            {
                return false;
            }
            if (arr[newidx] == key)
            {
                return true;
            }
        }
        return false;
    }
    void deletion(int key)
    {
        int idx1 = hashFunc1(key);
        int idx2 = hashFunc2(key);
        for (int i = 0; i < size; i++)
        {
            int newidx = (idx1 + i * idx2) % size;

            if (arr[newidx] == key)
            {
                arr[newidx] = -2;
                return;
            }
        }
        cout << "Not found!" << endl;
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