#include <iostream>
using namespace std;

int getMin(int *arr, int n)
{
    int min = arr[0];
    for (int i = 0; i < n; i++)
    {
        if (arr[i] < min)
        {
            min = arr[i];
        }
    }
    return min;
}
int getMax(int *arr, int n)
{
    int max = arr[0];
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }
    return max;
}
int transform(int *arr, int n)
{
    int min = getMin(arr, n);
    int offset = 0;
    if (min < 0)
    {
        offset = -min;
    }
    for (int i = 0; i < n; i++)
    {
        arr[i] += offset;
    }
    return offset;
}
void print(int *arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}
void countingSort(int *arr, int n, int exp)
{
    int *temp = new int[n];
    int count[10] = {0};
    for (int i = 0; i < n; i++)
    {
        int digit = (arr[i] / exp) % 10;
        count[digit]++;
    }

    for (int i = 1; i < 10; i++)
    {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--)
    {
        int digit = (arr[i] / exp) % 10;
        temp[--count[digit]] = arr[i];
    }
    for (int i = 0; i < n; i++)
    {
        arr[i] = temp[i];
    }

    delete[] temp;
}
void radixSort(int *arr, int n)
{

    int max = getMax(arr, n);

    for (int exp = 1; max / exp > 0; exp *= 10)
    {
        countingSort(arr, n, exp);
    }
}
void reverseTranS(int *arr, int n, int offset)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] -= offset;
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
    int offset = transform(arr, n);
    radixSort(arr, n);
    reverseTranS(arr, n, offset);
    print(arr, n);
    delete[] arr;
}