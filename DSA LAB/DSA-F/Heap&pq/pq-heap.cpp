#include <iostream>
using namespace std;

class Node
{
public:
    int priority;
    int val;
};

class Pq
{
public:
    Node *arr;
    int size;
    int cap;
    Pq(int cap)
    {
        this->cap = cap;
        arr = new Node[cap];
        size = 0;
    }
    void insert(int val, int p)
    {
        if (size == cap)
        {
            return;
        }
        arr[size].val = val;
        arr[size].priority = p;
        int idx = size;
        size++;
        while (idx > 0)
        {
            int p = (idx - 1) / 2;
            if (arr[idx].priority > arr[p].priority || (arr[idx].priority == arr[p].priority && arr[idx].val > arr[p].val))
            {
                Node temp = arr[idx];
                arr[idx] = arr[p];
                arr[p] = temp;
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
        return arr[0].val;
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
            int largest = idx;
            if (l < size && (arr[l].priority > arr[largest].priority || (arr[l].priority == arr[largest].priority && arr[l].val > arr[largest].val)))
            {
                largest = l;
            }
            if (r < size && (arr[r].priority > arr[largest].priority || (arr[r].priority == arr[largest].priority && arr[r].val > arr[largest].val)))
            {
                largest = r;
            }
            if (largest != idx)
            {
                Node temp = arr[idx];
                arr[idx] = arr[largest];
                arr[largest] = temp;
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
            cout << arr[i].val << " ";
        }
        cout << endl;
    }
};
void heapify(Node arr[], int n, int i)
{
    if (i >= n)
    {
        return;
    }
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    int largest = i;

    if (l < n && (arr[l].priority > arr[largest].priority || (arr[l].priority == arr[largest].priority && arr[l].val > arr[largest].val)))
    {
        largest = l;
    }
    if (r < n && (arr[r].priority > arr[largest].priority || (arr[r].priority == arr[largest].priority && arr[r].val > arr[largest].val)))
    {
        largest = r;
    }
    if (largest != i)
    {
        Node temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        heapify(arr, n, largest);
    }
}
int main()
{
    Pq pq(10);
    pq.insert(2, 4);
    pq.insert(4, 5);
    pq.insert(6, 1);
    pq.insert(8, 2);
    pq.insert(99, 3);
    pq.insert(12, 2);
    pq.insert(10, 5);
    pq.print();
}