#include <iostream>
#include <string>
using namespace std;
bool wordBreak(string s, int start, string (&dic)[5], int n)
{
    if (start == s.length())
    {
        return true;
    }

    for (int i = 0; i < n; i++)
    {
        string w = dic[i];
        if (s.substr(start, w.length()) == w)
        {
            if (wordBreak(s, start + w.length(), dic, n))
            {
                return true;
            }
        }
    }
    return false;
}
int main()
{
    string s = "catsanddog";
    string dic[] = {"cat", "cats", "and", "sand", "dog"};
    int n = 5;
    if (wordBreak(s, 0, dic, n))
    {
        cout << "Found!" << endl;
    }
    else
    {
        cout << "Not Found!" << endl;
    }
}