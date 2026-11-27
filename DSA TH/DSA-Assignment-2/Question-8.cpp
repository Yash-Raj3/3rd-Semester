#include <iostream>
#include <string>
using namespace std;

int co = 0;

void solve(int m[][20], int visited[][20],
           int n, int r, int c, string path)
{
    if (r < 0 || c < 0 || r >= n || c >= n)
        return;

    if (m[r][c] == 0 || visited[r][c] == 1)
        return;

    if (r == n - 1 && c == n - 1)
    {
        cout << path << endl;
        co++;
        return;
    }

    visited[r][c] = 1;

    solve(m, visited, n, r - 1, c, path + "U");
    solve(m, visited, n, r + 1, c, path + "D");
    solve(m, visited, n, r, c - 1, path + "L");
    solve(m, visited, n, r, c + 1, path + "R");

    visited[r][c] = 0;
}

int main()
{
    int n;

    cout << "Enter grid size: ";
    cin >> n;

    if (n <= 0 || n > 20)
        return 0;

    int m[20][20];
    int visited[20][20] = {0};

    cout << "Enter grid:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cin >> m[i][j];
    }

    solve(m, visited, n, 0, 0, "");

    if (co == 0)
        cout << "No path exists.";

    cout << "\nTotal paths: " << co << endl;

    return 0;
}