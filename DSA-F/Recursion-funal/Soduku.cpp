#include <iostream>
using namespace std;
bool isSafe(char (&board)[9][9], int r, int c, char d)
{
    for (int i = 0; i < 9; i++)
    {
        if (board[i][c] == d)
        {
            return false;
        }
    }
    for (int j = 0; j < 9; j++)
    {
        if (board[r][j] == d)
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
            if (board[i][j] == d)
            {
                return false;
            }
        }
    }
    return true;
}
bool solve(char (&board)[9][9], int r, int c)
{
    if (r == 9)
    {
        return true;
    }

    int nextR = r;
    int nextC = c + 1;

    if (nextC == 9)
    {
        nextR = r + 1;
        nextC = 0;
    }

    if (board[r][c] != '.')
    {
        return solve(board, nextR, nextC);
    }
    for (int d = '1'; d <= '9'; d++)
    {
        if (isSafe(board, r, c, d))
        {
            board[r][c] = d;
            if (solve(board, nextR, nextC))
            {
                return true;
            }
            board[r][c] = '.';
        }
    }
    return false;
}

int main()
{
    char board[9][9] = {
        {'5', '3', '.', '.', '7', '.', '.', '.', '.'},
        {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
        {'.', '9', '8', '.', '.', '.', '.', '6', '.'},
        {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
        {'4', '.', '.', '8', '.', '3', '.', '.', '1'},
        {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
        {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
        {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
        {'.', '.', '.', '.', '8', '.', '.', '7', '9'}};

    if (solve(board, 0, 0))
    {

        cout << "Solved Sudoku:\n";

        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 9; j++)
            {
                cout << board[i][j] << " ";
            }
            cout << endl;
        }
    }
    else
    {
        cout << "No solution";
    }
}
