#include <iostream>
using namespace std;
bool isSafe(char (&board)[9][9], int r, int c, char d)
{
    for (int i = 0; i < 9; i++)
    {
        if (board[r][i] == d)
        {
            return false;
        }
    }
    for (int i = 0; i < 9; i++)
    {
        if (board[i][c] == d)
        {
            return false;
        }
    }
    int sr = (r / 3) * 3, sc = (c / 3) * 3;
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

    int nextr = r, nextc = c + 1;
    if (c == 9)
    {
        nextc = 0;
        nextr = r + 1;
    }

    if (board[r][c] != '.')
    {
        return solve(board, nextr, nextc);
    }
    for (char dig = '1'; dig <= '9'; dig++)
    {
        if (isSafe(board, r, c, dig))
        {
            board[r][c] = dig;
            if (solve(board, nextr, nextc))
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