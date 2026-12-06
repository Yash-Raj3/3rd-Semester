#include <iostream>
using namespace std;
void partition(int *arr, int l, int &lt, int &gt, int h)
{
    int pivot = arr[l];
    lt = l;
    gt = h;
    int i = l;
    while (i <= gt)
    {
        if (arr[i] < pivot)
        {
            swap(arr[i], arr[lt]);
            i++;
            lt++;
        }
        else if (arr[i] > pivot)
        {
            swap(arr[i], arr[gt]);
            gt--;
        }
        else
        {
            i++;
        }
    }
}
void QuickSort(int *arr, int l, int h)
{

    if (l < h)
    {
        int lt, gt;
        partition(arr, l, lt, gt, h);
        QuickSort(arr, l, lt - 1);
        QuickSort(arr, gt + 1, h);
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
        cout << "Enter " << i << ": ";
        cin >> arr[i];
    }
    QuickSort(arr, 0, n - 1);
    print(arr, n);

    int count[6] = {0};
    for (int i = 0; i < n; i++)
    {
        count[arr[i]]++;
    }
    int max = 0;
    int sum = 0;
    for (int i = 0; i < 6; i++)
    {
        if (count[i] != 0)
        {
            cout << "Rating " << i << ": " << count[i] << endl;
        }
        if (count[i] > count[max])
        {
            max = i;
        }
        sum += count[i];
    }
    cout << "Most Frequent Rating: " << max << endl;
    cout << "frequency: " << count[max] << endl;

    cout << "Median Rating: " << sum / 5 << endl;
    float p = (float)((((float)count[4] + (float)count[5]) / n) * 100);
    cout << "Satisfied Customer: " << (count[4] + count[5]) << endl;
    cout << "Customer Satisfication Percentage: " << p << endl;

    delete[] arr;
}
