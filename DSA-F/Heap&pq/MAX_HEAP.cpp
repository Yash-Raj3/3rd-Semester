#include <iostream>
using namespace std;

class mH
{
public:
    int *arr;
    int cap;
    int size;
    mH(int cap)
    {
        this->cap = cap;
        arr = new int[cap];
        size = 0;
    }
    ~mH()
    {
        delete[] arr;
    }
    int Pnode(int idx)
    {
        return (idx - 1) / 2;
    }
    int lC(int idx)
    {
        return (2 * idx) + 1;
    }
    int rC(int idx)
    {
        return (2 * idx) + 2;
    }
    void swap(int &a, int &b)
    {
        int t = a;
        a = b;
        b = t;
    }
    void insert(int val)
    {
        if (size == cap)
        {
            return;
        }
        arr[size] = val;
        int idx = size;
        size++;
        while (idx > 0)
        {
            int p = Pnode(idx);
            if (arr[p] < arr[idx])
            {
                swap(arr[p], arr[idx]);
                idx = p;
            }
            else
            {
                return;
            }
        }
    }
    int peek()
    {
        if (size == 0)
        {
            return -1;
        }
        return arr[0];
    }
    void print()
    {
        for (int i = 0; i < size; i++)
        {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
    void deletion()
    {
        if (size == 0)
        {
            return;
        }
        arr[0] = arr[size - 1];
        size--;
        int idx = 0;
        while (idx < size)
        {
            int l = lC(idx);
            int r = rC(idx);

            if (l < size && arr[idx] < arr[l])
            {
                swap(arr[l], arr[idx]);
                idx = l;
            }
            else if (r < size && arr[idx] < arr[r])
            {
                swap(arr[r], arr[idx]);
                idx = r;
            }
            else
            {
                return;
            }
        }
    }
};
void heapify(int arr[], int n, int i)
{
    if (i >= n)
    {
        return;
    }
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    int largest = i;
    if (l < n && arr[l] > arr[largest])
    {
        largest = l;
    }
    if (r < n && arr[r] > arr[largest])
    {
        largest = r;
    }
    if (largest != i)
    {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}
int main()
{
    mH maxH(10);
    int arr[] = {2, 4, 5, 6, 7, 8};
    for (int i = 0; i < (sizeof(arr)) / (sizeof(arr[0])); i++)
    {
        maxH.insert(arr[i]);
    }
    maxH.print();
    maxH.insert(9);
    maxH.print();
    maxH.deletion();
    maxH.print();
    mH maxH2(10);
    int arr2[] = {3, 2, 1, 8, 9, 10, 11, 22};
    int n = sizeof(arr2) / (sizeof(arr2[0]));
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr2, n, i);
    }
    for (int i = 0; i < n; i++)
    {
        cout << arr2[i] << " ";
    }
}