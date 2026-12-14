#include <iostream>
using namespace std;
void printS(int *ans, int n)
{
    cout << "{";
    for (int i = 0; i < n; i++)
    {
        cout << ans[i] << ",";
    }
    cout << "} ";
}
void subset(int *arr, int n, int i, int *ans, int j)
{
    if (i == n)
    {
        printS(ans, j);
        return;
    }

    ans[j] = arr[i];
    subset(arr, n, i + 1, ans, j + 1);
    subset(arr, n, i + 1, ans, j);
}
bool isSafe(int **arr, int row, int col, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (arr[i][col] == 1)
        {
            return false;
        }
    }
    for (int j = 0; j < n; j++)
    {
        if (arr[row][j] == 1)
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
void printB(int **arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (arr[i][j] == 1)
            {
                cout << "Q ";
            }
            else
            {
                cout << ". ";
            }
        }
        cout << endl;
    }
}
void queen(int **arr, int n, int i)
{
    if (i == n)
    {
        printB(arr, n);
        return;
    }
    for (int j = 0; j < n; j++)
    {
        if (isSafe(arr, i, j, n))
        {
            arr[i][j] == 1;
            queen(arr, n, i + 1);
            arr[i][j] = 0;
        }
    }
}

void ratInMaze(int **arr, int n, int r, int c, string path)
{
    if (r < 0 || c < 0 || r >= n || c >= n || arr[r][c] == 0 || arr[r][c] == -1)
    {
        return;
    }
    if (r == n - 1 && c == n - 1)
    {
        cout << path << endl;
        return;
    }

    arr[r][c] == -1;
    ratInMaze(arr, n, r + 1, c, path + "D");
    ratInMaze(arr, n, r - 1, c, path + "U");
    ratInMaze(arr, n, r, c + 1, path + "R");
    ratInMaze(arr, n, r, c - 1, path + "L");
    arr[r][c] == 1;
}
void printP(int *arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}
void permutation(int *arr, int n, int i)
{
    if (i == n)
    {
        printP(arr, n);
        return;
    }
    for (int j = i; j < n; j++)
    {
        swap(arr[i], arr[j]);
        permutation(arr, n, i + 1);
        swap(arr[i], arr[j]);
    }
}

bool wordSearcher(char **arr, int r, int c, int n, string s, int idx)
{
    if (r < 0 || c < 0 || r >= n || c >= n || arr[r][c] == '!' || arr[r][c] != s[idx])
    {
        return false;
    }
    if (idx == s.length())
    {
        return true;
    }
    char ch = arr[r][c];
    arr[r][c] = '!';
    if (wordSearcher(arr, r + 1, c, n, s, idx + 1) || wordSearcher(arr, r - 1, c, n, s, idx + 1) || wordSearcher(arr, r, c + 1, n, s, idx + 1) || wordSearcher(arr, r, c - 1, n, s, idx + 1))
    {
        arr[r][c] = ch;
        return true;
    }
    arr[r][c] = ch;
    return false;
}
bool isSafeS(char **arr, int r, int c, char dig)
{
    for (int i = 0; i < 9; i++)
    {
        if (arr[i][c] == dig)
        {
            return false;
        }
    }
    for (int j = 0; j < 9; j++)
    {
        if (arr[r][j] == dig)
        {
            return false;
        }
    }
    int sr = (r / 3) * 3;
    int sc = (c / 3) * 3;
    for (int i = sr; i <= sr + 2; i++)
    {
        for (int j = sc; j <= sc + 2; j++)
        {
            if (arr[i][j] == dig)
            {
                return false;
            }
        }
    }
    return true;
}

bool soduku(char **arr, int r, int c)
{
    if (r == 9)
    {
        return true;
    }

    int nextr = r;
    int nextc = c + 1;
    if (nextc == 9)
    {
        nextr = r + 1;
        nextc = 0;
    }

    if (arr[r][c] != '.')
    {
        return soduku(arr, nextr, nextc);
    }

    for (char dig = '1'; dig <= '9'; dig++)
    {
        if (isSafeS(arr, r, c, dig))
        {
            arr[r][c] = dig;
            if (soduku(arr, nextr, nextc))
            {
                return true;
            }
            arr[r][c] = '.';
        }
    }
    return false;
}
bool ispal(string s, int st, int e)
{
    while (st < e)
    {

        if (s[st] != s[e])
        {
            return false;
        }
        st++;
        e--;
    }
    return true;
}
void palPartition(string s, string (&p)[30], int count, int idx)
{
    if (idx == s.length())
    {
        for (int i = 0; i < count; i++)
        {
            cout << p[i] << " ";
        }
        cout << endl;
        return;
    }
    for (int i = idx; i < s.length(); i++)
    {
        if (ispal(s, idx, i))
        {
            string temp = "";
            for (int j = idx; j <= i; j++)
            {
                temp += s[j];
            }
            p[count] = temp;
            palPartition(s, p, count + 1, i + 1);
        }
    }
}
int main()
{

    string s = "aab";
    string p[30];
    palPartition(s, p, 0, 0);
}
