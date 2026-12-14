#include <iostream>
using namespace std;
class maxHeap
{
public:
    int *arr;
    int cap;
    int size;
    maxHeap(int c)
    {
        cap = c;
        arr = new int[cap];
        size = 0;
    }
    void insert(int v)
    {
        if (size == cap)
        {
            return;
        }
        arr[size] = v;
        int idx = size;
        size++;
        while (idx > 0)
        {
            int p = (idx - 1) / 2;
            if (arr[idx] > arr[p])
            {
                swap(arr[idx], arr[p]);
                idx = p;
            }
            else
            {
                return;
            }
        }
    }
    void remove()
    {
        arr[0] = arr[size - 1];
        size--;
        int idx = 0;
        while (idx < size)
        {
            int l = 2 * idx + 1;
            int r = 2 * idx + 2;
            int largest = idx;
            if (l < size && arr[l] > arr[largest])
            {
                largest = l;
            }
            if (r < size && arr[r] > arr[largest])
            {
                largest = r;
            }
            if (largest != idx)
            {
                swap(arr[idx], arr[largest]);
                idx = largest;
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
    int findidx(int v)
    {
        for (int i = 0; i < size; i++)
        {
            if (v == arr[i])
            {
                return i;
            }
        }
        return -1;
    }
    void removeidx(int v)
    {
        int idx = findidx(v);
        if (idx == -1)
        {
            return;
        }
        arr[idx] = arr[size - 1];
        size--;

        while (idx > 0)
        {
            int p = (idx - 1) / 2;

            if (arr[idx] > arr[p])
            {
                swap(arr[idx], arr[p]);
                idx = p;
            }
            else
                break;
        }

        while (true)
        {
            int l = 2 * idx + 1;
            int r = 2 * idx + 2;
            int largest = idx;

            if (l < size && arr[l] > arr[largest])
                largest = l;

            if (r < size && arr[r] > arr[largest])
                largest = r;

            if (largest != idx)
            {
                swap(arr[idx], arr[largest]);
                idx = largest;
            }
            else
                break;
        }
    }
};
void heapify(int *arr, int n, int i)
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
void buildHeap(int *arr, int n)
{

    for (int i = (n / 2) - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }
}

void heapSort(int *arr, int n)
{
    buildHeap(arr, n);

    int s = n - 1;
    while (s > 0)
    {
        swap(arr[0], arr[s]);
        heapify(arr, s, 0);
        s--;
    }
}
void print(int *arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main()
{
    maxHeap mh(10);
    mh.insert(10);
    mh.insert(30);
    mh.insert(40);
    mh.insert(50);
    mh.insert(90);
    mh.print();
    int n = 5;
    int *arr = new int[n];
    for (int i = 0; i < n; i++)
    {
        cout << "Enter: ";
        cin >> arr[i];
    }
    heapSort(arr, n);
    print(arr, n);
    mh.removeidx(40);
    mh.print();
}
