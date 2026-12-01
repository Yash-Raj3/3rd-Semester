#include <iostream>
using namespace std;
class Hashtable
{
public:
    int *arr;
    int size;
    int count;

    Hashtable(int n)
    {
        size = n;
        count = 0;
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
    void rehash()
    {
        int Osize = size;
        int *Oarr = arr;
        size = nextprime(size * 2);
        arr = new int[size];
        for (int i = 0; i < size; i++)
            arr[i] = -1;
        count = 0;
        for (int i = 0; i < Osize; i++)
        {

            if (Oarr[i] >= 0)
            {
                int index = hashFunc(Oarr[i]);
                while (arr[index] != -1)
                {
                    index = (index + 1) % size;
                }
                arr[index] = Oarr[i];
                count++;
            }
        }
        delete[] Oarr;
    }
    void insert(int key)
    {
        if (search(key))
        {
            return;
        }

        float load = (float)(count + 1) / (float)size;
        if (load > 0.7)
        {
            rehash();
        }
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
        count++;
    }
    void display()
    {
        for (int i = 0; i < size; i++)
        {
            if (arr[i] != -1 && arr[i] != -2)
            {
                cout << "Index " << i << ": " << arr[i] << endl;
            }
        }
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
                count--;
                return;
            }
            idx = (idx + 1) % size;
            if (idx == start)
            {
                break;
            }
        }
        cout << "Not Found!" << endl;
    }
};
int main()
{
    Hashtable h(5);

    h.insert(10);
    h.insert(20);
    h.insert(30);
    h.insert(40);
    h.insert(50);

    h.display();

    cout << "\nSearching 30: ";

    if (h.search(30))
        cout << "Found\n";
    else
        cout << "Not Found\n";

    h.deletion(20);

    h.display();
}
