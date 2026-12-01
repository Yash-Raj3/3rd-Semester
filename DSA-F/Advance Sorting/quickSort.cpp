#include <iostream>
using namespace std;
int partition(int *arr, int l, int r)
{
    int pivot = arr[r];
    int idx = l - 1;
    for (int i = l; i < r; i++)
    {
        if (arr[i] <= pivot)
        {
            idx++;
            swap(arr[idx], arr[i]);
        }
    }
    idx++;
    swap(arr[r], arr[idx]);

    return idx;
}
void quickSort(int *arr, int l, int r)
{
    if (l < r)
    {
        int j = partition(arr, l, r);
        quickSort(arr, l, j - 1);
        quickSort(arr, j + 1, r);
    }
}

int main()
{
    int n;
    cout << "Enter N: ";
    cin >> n;
    int *arr = new int[n];
    for (int i = 0; i < n; i++)
    {
        cout << "Enter " << i << ": ";
        cin >> arr[i];
    }
    quickSort(arr, 0, n - 1);
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    delete[] arr;
}
