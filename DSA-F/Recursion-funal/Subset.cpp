#include <iostream>
using namespace std;
void print(int *r, int n)
{
    cout << "{";
    for (int i = 0; i < n; i++)
    {
        cout << r[i] << " ";
    }
    cout << "}" << " ";
}
void subsets(int *arr, int n, int i, int *r, int j)
{
    if (i == n)
    {
        print(r, j);
        return;
    }

    r[j] = arr[i];
    subsets(arr, n, i + 1, r, j + 1);
    subsets(arr, n, i + 1, r, j);
}

int main()
{
    int n;
    cout << "Enter n: ";
    cin >> n;
    int *arr = new int[n];
    for (int i = 0; i < n; i++)
    {
        cout << "enter " << i << ": ";
        cin >> arr[i];
    }
    int *r = new int[n];
    subsets(arr, n, 0, r, 0);
    delete[] arr;
    delete[] r;
}
