#include <iostream>
using namespace std;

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
    print(arr, n);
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
int firstOcc(int *arr, int n, int x)
{
    int l = 0;
    int h = n - 1;
    int ans = -1;
    while (l <= h)
    {
        int mid = l + (h - l) / 2;

        if (arr[mid] >= x)
        {
            ans = mid;
            h = mid - 1;
        }
        else
        {
            l = mid + 1;
        }
    }
    return ans;
}
int lastOcc(int *arr, int n, int x)
{
    int l = 0;
    int h = n - 1;
    int ans = -1;
    while (l <= h)
    {
        int mid = l + (h - l) / 2;

        if (arr[mid] <= x)
        {
            ans = mid;
            l = mid + 1;
        }
        else
        {
            h = mid - 1;
        }
    }
    return ans;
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
    radixSort(arr, n);
    int l, u;
    cout << "Enter Lower and Upper Limit: ";
    cin >> l >> u;
    int mB = 0;
    for (int i = 0; i < n; i++)
    {
        if (arr[i] >= l && arr[i] <= u)
        {
            cout << arr[i] << " ";
            mB++;
        }
    }
    cout << endl;
    cout << "Number of Pakages: " << mB;
    delete[] arr;
}
