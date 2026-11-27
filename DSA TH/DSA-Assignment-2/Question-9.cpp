#include <iostream>
using namespace std;

int row[4], col[4];
int c = 0;

bool safe(int r, int c, int k)
{
    if (r == 3 && c == 3)
        return false;

    for (int i = 0; i < k; i++)
    {
        if (row[i] == r || col[i] == c)
            return false;

        int dr = r - row[i];
        int dc = c - col[i];

        if (dr == dc || dr == -dc)
            return false;
    }

    return true;
}

void solve(int k)
{
    if (k == 4)
    {
        c++;

        for (int i = 0; i < 4; i++)
            cout << "(" << row[i] << "," << col[i] << ") ";

        cout << endl;
        return;
    }

    int start = 0, end = 6;

    if (k == 0)
        end = 1;

    for (int r = start; r < end; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            if (safe(r, c, k))
            {
                row[k] = r;
                col[k] = c;

                solve(k + 1);
            }
        }
    }
}

int main()
{
    solve(0);

    cout << "\nTotal arrangements: " << c << endl;

    return 0;
}