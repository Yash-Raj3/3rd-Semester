#include <iostream>
using namespace std;

class hashTable
{
public:
    int *arr;
    int cap;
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
    hashTable(int c)
    {

        cap = nextprime(c);
        arr = new int[cap];
        for (int i = 0; i < cap; i++)
        {
            arr[i] = -1;
        }
    }

    int hashF(int v)
    {
        return v % cap;
    }
    void insert(int v)
    {
        int idx = hashF(v);
        for (int i = 0; i < cap; i++)
        {
            int newidx = (idx + i * i) % cap;
            if (arr[newidx] == -1 || arr[newidx] == -2)
            {
                arr[newidx] = v;
                return;
            }
        }
    }
    void remove(int v)
    {
        int idx = hashF(v);
        for (int i = 0; i < cap; i++)
        {
            int newidx = (idx + i * i) % cap;
            if (arr[newidx] == -1 || arr[newidx] == -2)
            {
                return;
            }
            if (arr[newidx] == v)
            {
                arr[newidx] = -2;
                return;
            }
        }
    }
};