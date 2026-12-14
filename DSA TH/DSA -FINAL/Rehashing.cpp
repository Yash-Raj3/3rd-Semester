#include <iostream>
using namespace std;

class Hashtable
{
public:
    int *arr;
    int cap;
    int count;

    bool isprime(int v)
    {
        if (v < 2)
        {
            return false;
        }
        for (int i = 2; i * i <= v; i++)
        {
            if (v % i == 0)
            {
                return false;
            }
        }
        return true;
    }
    int nextP(int v)
    {
        while (!isprime(v))
        {
            v++;
        }
        return v;
    }
    Hashtable(int c)
    {
        cap = nextP(c);
        arr = new int[cap];
        for (int i = 0; i < cap; i++)
        {
            arr[i] = -1;
        }
        count = 0;
    }
    ~Hashtable()
    {
        delete[] arr;
    }
    int hashF(int key)
    {
        return key % cap;
    }
    void rehash()
    {
        int osize = cap;
        int *Oarr = arr;
        cap = nextP(cap * 2);
        delete[] arr;
        arr = new int[cap];
        for (int i = 0; i < cap; i++)
            arr[i] = -1;

        count = 0;
        for (int i = 0; i < osize; i++)
        {
            if (Oarr[i] >= 0)
            {
                int idx = hashF(Oarr[i]);
                while (arr[idx] != -1)
                {
                    idx = (idx + 1) % cap;
                }
                arr[idx] = Oarr[i];
                count++;
            }
        }
        delete[] Oarr;
    }
    void insert(int v)
    {
        int lf = ((float)(count + 1) / (float)cap);
        if (lf > 0.7)
        {
            rehash();
        }

        int idx = hashF(v);
    }
};