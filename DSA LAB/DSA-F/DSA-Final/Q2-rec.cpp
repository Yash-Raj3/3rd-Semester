#include <iostream>
using namespace std;

bool isSafe(int **arr, int row, int col, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (arr[i][col] == 1)
        {
            return false;
        }
    }
    for (int i = 0; i < n; i++)
    {
        if (arr[row][i] == 1)
        {
            return false;
        }
    }
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
    {
        if (arr[i][j] == 1)
        {
            return false;
        }
    }
    for (int i = row, j = col; i >= 0 && j < n; i--, j++)
    {
        if (arr[i][j] == 1)
        {
            return false;
        }
    }
    return true;
}
void print(int **arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (arr[i][j] == 1)
            {
                cout << "T ";
            }
            else
            {
                cout << ". ";
            }
        }
        cout << endl;
    }
    cout << endl;
}

void solve(int **arr, int n, int i)
{
    if (i == n)
    {
        print(arr, i);
        return;
    }

    for (int col = 0; col < n; col++)
    {
        if (isSafe(arr, i, col, n))
        {
            arr[i][col] = 1;
            solve(arr, n, i + 1);
            arr[i][col] = 0;
        }
    }
}
int main()
{

    int n = 4;
    int **arr = new int *[n];
    for (int i = 0; i < n; i++)
    {
        arr[i] = new int[n];
        for (int j = 0; j < n; j++)
        {
            arr[i][j] = 0;
        }
    }
    solve(arr, n, 0);
}