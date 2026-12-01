#include <iostream>
using namespace std;

class Hashtable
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

    Hashtable(int n)
    {
        this->size = nextprime(n);
        arr = new int[size];
        for (int i = 0; i < size; i++)
        {
            arr[i] = -1;
        }
    }
    ~Hashtable()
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

        for (int i = 0; i < size; i++)
        {
            int newidx = (idx + (i * i)) % size;
            if (arr[newidx] == -1 || arr[newidx] == -2)
            {
                arr[newidx] = key;
                return;
            }
        }
        cout << "Insertion Failed for " << key << endl;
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
    void deletion(int key)
    {
        int idx = hashFunc(key);
        for (int i = 0; i < size; i++)
        {
            int newIdx = (idx + i * i) % size;
            if (arr[newIdx] == key)
            {
                arr[newIdx] = -2;
                return;
            }
        }
        cout << "Not Found!" << endl;
    }
    bool search(int key)
    {
        int idx = hashFunc(key);
        for (int i = 0; i < size; i++)
        {
            int newIdx = (idx + i * i) % size;
            if (arr[newIdx] == -1)
            {
                return false;
            }
            if (arr[newIdx] == key)
            {
                return true;
            }
        }
        return false;
    }
};
int main()
{
    Hashtable ht(10);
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