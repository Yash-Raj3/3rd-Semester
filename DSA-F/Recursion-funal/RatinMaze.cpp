#include <iostream>
using namespace std;
void ratinmaze(int (&m)[4][4], int r, int c, int n, string path)
{
    if (r < 0 || c < 0 || r >= n || c >= n || m[r][c] == 0 || m[r][c] == -1)
    {
        return;
    }
    if (r == n - 1 && c == n - 1)
    {
        cout << path << endl;
        return;
    }
    m[r][c] = -1;
    ratinmaze(m, r + 1, c, n, path + "D");
    ratinmaze(m, r - 1, c, n, path + "U");
    ratinmaze(m, r, c + 1, n, path + "R");
    ratinmaze(m, r, c - 1, n, path + "L");
    m[r][c] = 1;
}

int main()
{
    int n = 4;
    int maze[4][4] = {
        {1, 1, 0, 0},
        {1, 1, 1, 0},
        {0, 1, 1, 1},
        {0, 0, 1, 1}};
    string path = "";
    ratinmaze(maze, 0, 0, n, path);
}