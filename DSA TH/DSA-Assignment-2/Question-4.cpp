#include <iostream>
using namespace std;

class MinHeap
{
public:
    int arr[100];
    int size;
    MinHeap()
    {
        size = 0;
    }

    void swap(int &a, int &b)
    {
        int temp = a;
        a = b;
        b = temp;
    }

    void siftUp(int i)
    {
        while (i > 0)
        {
            int p = (i - 1) / 2;

            if (arr[i] < arr[p])
            {
                swap(arr[i], arr[p]);
                i = p;
            }
            else
                break;
        }
    }

    void siftDown(int i)
    {
        while (true)
        {
            int smallest = i;
            int l = 2 * i + 1;
            int r = 2 * i + 2;

            if (l < size && arr[l] < arr[smallest])
                smallest = l;

            if (r < size && arr[r] < arr[smallest])
                smallest = r;

            if (smallest == i)
                break;

            swap(arr[i], arr[smallest]);
            i = smallest;
        }
    }

    void insert(int v)
    {
        arr[size] = v;
        size++;
        siftUp(size - 1);
    }

    int extractMin()
    {
        if (size == 0)
            return -1;

        int ans = arr[0];

        arr[0] = arr[size - 1];
        size--;

        if (size > 0)
            siftDown(0);

        return ans;
    }

    void decreaseKey(int index, int value)
    {
        if (index < 0 || index >= size || value > arr[index])
            return;

        arr[index] = value;
        siftUp(index);
    }

    void display()
    {
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";

        cout << endl;
    }
};

int main()
{
    MinHeap h;

    int arr[] = {5, 11, 8, 14, 17, 9, 12, 20, 16, 19};

    for (int i = 0; i < 10; i++)
    {
        h.insert(arr[i]);
    }

    cout << "Initial heap: ";
    h.display();

    h.insert(6);
    cout << "After inserting 6: ";
    h.display();

    h.insert(4);
    cout << "After inserting 4: ";
    h.display();

    cout << "Extracted: " << h.extractMin() << endl;
    cout << "Heap: ";
    h.display();

    cout << "Extracted: " << h.extractMin() << endl;
    cout << "Heap: ";
    h.display();

    h.decreaseKey(7, 3);

    cout << "After decreaseKey: ";
    h.display();

    return 0;
}