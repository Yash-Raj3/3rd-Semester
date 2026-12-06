#include <iostream>
using namespace std;

void sum(int *arr, int *ans, int idx, int count, int target, int n)
{
    if (target == 0)
    {
        for (int i = 0; i < count; i++)
        {
            cout << ans[i] << " ";
        }
        cout << endl;
        return;
    }
    if (idx == n || target < 0)
    {
        return;
    }
    ans[count] = arr[idx];
    sum(arr, ans, idx + 1, count + 1, target - arr[idx], n);
    sum(arr, ans, idx + 1, count, target, n);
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
    int t;
    cout << "Enter Target: ";
    cin >> t;
    int *ans = new int[n];

    sum(arr, ans, 0, 0, t, n);
    delete[] arr;
    delete[] ans;
}
