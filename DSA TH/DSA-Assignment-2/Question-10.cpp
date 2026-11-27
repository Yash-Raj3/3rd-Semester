#include <iostream>
using namespace std;

int arr[100];
int ans[100];
int c = 0;

void solve(int n, int N, int S, int start, int sum, int k)
{
    if (k == N)
    {
        if (sum == S)
        {
            for (int i = 0; i < N; i++)
                cout << ans[i];

            cout << endl;
            c++;
        }

        return;
    }

    for (int i = start; i < n; i++)
    {
        if (sum + arr[i] <= S)
        {
            ans[k] = arr[i];

            solve(n, N, S, i + 1,
                  sum + arr[i], k + 1);
        }
    }
}

int main()
{
    int n, N, S;

    cout << "Enter number of allowed digits: ";
    cin >> n;

    cout << "Enter allowed digits:\n";

    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "Enter N: ";
    cin >> N;

    cout << "Enter target sum: ";
    cin >> S;

    solve(n, N, S, 0, 0, 0);

    if (c == 0)
        cout << "No valid combination exists.";

    cout << "\nTotal combinations: " << c << endl;
}