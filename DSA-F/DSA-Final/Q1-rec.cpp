#include <iostream>
using namespace std;
void Maze(int (&arr)[3][3], int n, int r, int c, string path, int &p)
{
    if (r < 0 || c < 0 || r >= n || c >= n || arr[r][c] == 0 || arr[r][c] == -1)
    {
        return;
    }
    if (r == n - 1 && c == n - 1)
    {
        cout << path << endl;
        p++;
        return;
    }
    arr[r][c] = -1;
    Maze(arr, n, r + 1, c, path + "D", p);
    Maze(arr, n, r - 1, c, path + "U", p);
    Maze(arr, n, r, c + 1, path + "R", p);
    Maze(arr, n, r, c - 1, path + "L", p);
    arr[r][c] = 1;
}

int main()
{
    int n = 3;
    int arr[3][3] = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    string p = "";
    int path = 0;
    Maze(arr, n, 0, 0, p, path);
    cout << "Total Path: " << path << endl;
}