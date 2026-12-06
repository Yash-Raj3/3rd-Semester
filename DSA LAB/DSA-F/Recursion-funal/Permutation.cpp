#include <iostream>
using namespace std;
void print(int *arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i];
    }
    cout << endl;
}
void permutation(int *arr, int n, int i)
{
    if (i == n)
    {
        print(arr, n);
        return;
    }
    for (int j = i; j < n; j++)
    {
        swap(arr[i], arr[j]);
        permutation(arr, n, i + 1);
        swap(arr[i], arr[j]);
    }
}

int main()
{
    int n;
    cout << "Enter n: ";
    cin >> n;
    int *arr = new int[n];
    for (int i = 0; i < n; i++)
    {
        cout << "Enter " << i << ": ";
        cin >> arr[i];
    }
    permutation(arr, n, 0);
    delete[] arr;
}