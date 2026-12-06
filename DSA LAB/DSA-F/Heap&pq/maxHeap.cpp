#include <iostream>
using namespace std;

class maxheap
{
public:
    int arr[100];
    int size;
    maxheap()
    {
        arr[0] = 0;
        size = 0;
    }
    void insert(int val)
    {
        arr[++size] = val;
        int idx = size;
        while (idx > 1)
        {
            int parent = idx / 2;
            if (arr[parent] < arr[idx])
            {
                swap(arr[parent], arr[idx]);
                idx = parent;
            }
            else
            {
                return;
            }
        }
    }
    
    void deletion()
    {
        if (size == 0)
        {
            return;
        }

        arr[1] = arr[size];
        size--;

        int idx = 1;
        while (idx < size)
        {
            int left = 2 * idx;
            int right = 2 * idx + 1;
            if (left < size && arr[idx] < arr[left])
            {
                swap(arr[idx], arr[left]);
                idx = left;
            }
            else if (right < size && arr[idx] < arr[right])
            {
                swap(arr[idx], arr[right]);
                idx = right;
            }
            else
            {
                return;
            }
        }
    }

    void print()
    {
        for (int i = 1; i <= size; i++)
        {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};
void heapify(int arr[], int n, int i)
{
    if (n == 0)
    {
        return;
    }
    int largest = i;
    int left = 2 * i;
    int right = 2 * i + 1;
    if (left <= n && arr[left] > arr[largest])
    {
        largest = left;
    }
    if (right <= n && arr[right] > arr[largest])
    {
        largest = right;
    }

    if (largest != i)
    {
        swap(arr[largest], arr[i]);
        heapify(arr, n, largest);
    }
}
void heapsort(int arr[], int n)
{
    if (n == 0)
    {
        return;
    }
    int s = n;
    while (s > 1)
    {
        swap(arr[1], arr[s]);
        s--;

        heapify(arr, s, 1);
    }
}
int main()
{
    maxheap mh;
    mh.insert(10);
    mh.insert(50);
    mh.insert(30);
    mh.insert(100);
    mh.print();
    mh.deletion();
    mh.print();
    int arr[6] = {0, 54, 53, 55, 52, 50};
    int n = 5;
    for (int i = n / 2; i > 0; i--)
    {
        heapify(arr, n, i);
    }
    for (int i = 1; i <= n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
    heapsort(arr, n);
    for (int i = 1; i < n; i++)
    {
        cout << arr[i] << " ";
    }
}