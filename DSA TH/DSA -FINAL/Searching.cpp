#include <iostream>
using namespace std;

void linearSearch(int *arr, int n, int v)
{
    for (int i = 0; i < n; i++)
    {
        if (v == arr[i])
        {
            cout << "Found!" << endl;
            return;
        }
    }
}
void binarySearch(int *arr, int l, int r, int key)
{
    while (l <= r)
    {
        int mid = l + (r - l) / 2;
        if (arr[mid] == key)
        {
            cout << "Found!" << endl;
            return;
        }
        if (key > arr[mid])
        {
            l = mid + 1;
        }
        if (key < arr[mid])
        {
            r = mid - 1;
        }
    }
    cout << "Not Found!" << endl;
}
bool binarySearchR(int *arr, int l, int r, int key)
{
    if (l > r)
    {
        return false;
    }

    int mid = l + (r - l) / 2;
    if (arr[mid] == key)
    {
        return true;
    }
    if (key > arr[mid])
    {
        return binarySearchR(arr, mid + 1, r, key);
    }
    if (key < arr[mid])
    {
        return binarySearchR(arr, l, mid - 1, key);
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
    int n;
    cout << "Enter n: ";
    cin >> n;
    int *arr = new int[n];
    for (int i = 0; i < n; i++)
    {
        cout << "Enter element " << i << ": ";
        cin >> arr[i];
    }

    print(arr, n);
    if (binarySearchR(arr, 0, n - 1, 2))
    {
        cout << "Found!" << endl;
    }

    delete[] arr;
}