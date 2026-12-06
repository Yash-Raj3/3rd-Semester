#include <iostream>
using namespace std;

class minH
{
public:
    int *arr;
    int cap;
    int size;
    minH(int cap)
    {
        this->cap = cap;
        arr = new int[cap];
        size = 0;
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
            int p = (idx - 1) / 2;
            if (arr[p] > arr[idx])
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
            int l = 2 * idx + 1;
            int r = 2 * idx + 2;
            int smallest = idx;
            if (l < size && arr[smallest] > arr[l])
            {
                smallest = l;
            }
            if (r < size && arr[smallest] > arr[r])
            {
                smallest = r;
            }
            if (smallest != idx)
            {
                swap(arr[idx], arr[smallest]);
                idx = smallest;
            }
            else
            {
                return;
            }
        }
    }
    void print()
    {
        for (int i = 0; i < size; i++)
        {
            cout << arr[i] << " ";
        }
        cout << endl;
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
    int smallest = i;
    if (l < n && arr[l] < arr[smallest])
    {
        smallest = l;
    }
    if (r < n && arr[r] < arr[smallest])
    {
        smallest = r;
    }
    if (smallest != i)
    {
        swap(arr[i], arr[smallest]);
        heapify(arr, n, smallest);
    }
}
int main()
{
    minH mh(10);
    mh.insert(19);
    mh.insert(2);
    mh.insert(0);
    mh.insert(22);
    mh.insert(12);
    mh.insert(32);
    mh.print();

    int arr[] = {9, 3, 2, 1, 5, 6, 77, 12};
    int n = (sizeof(arr)) / (sizeof(arr[0]));
    for (int i = (n - 1) / 2; i >= 0; i--)
    {
        heapify(arr, n, i);
    }
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}