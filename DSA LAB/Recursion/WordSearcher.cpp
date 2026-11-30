#include <iostream>
#include <string>
using namespace std;

bool issafe(char **board, int r, int c, int n, char ch)
{
    if (r < 0 || c < 0 || r >= n || c >= n ||
        board[r][c] == '#' || board[r][c] != ch)
    {
        return false;
    }

    return true;
}

bool wordsearch(char **board, int r, int c, int n, string word, int idx)
{
    if (idx == word.length())
    {
        return true;
    }
    if (issafe(board, r, c, n, word[idx]))
    {
        char temp = board[r][c];
        board[r][c] = '#';

        // Down
        if (wordsearch(board, r + 1, c, n, word, idx + 1))
            return true;

        // Up
        if (wordsearch(board, r - 1, c, n, word, idx + 1))
            return true;

        // Right
        if (wordsearch(board, r, c + 1, n, word, idx + 1))
            return true;

        // Left
        if (wordsearch(board, r, c - 1, n, word, idx + 1))
            return true;

        // Back Tracking
        board[r][c] = temp;
    }
    return false;
}

int main()
{
}