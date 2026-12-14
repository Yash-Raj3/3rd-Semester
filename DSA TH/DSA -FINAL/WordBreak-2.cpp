#include <iostream>
#include <string>
using namespace std;
void wordBreak(string s, int start, string (&dic)[5], int n, string ans)
{
    if (start == s.length())
    {
        cout << ans << " ";
        return;
    }

    for (int i = 0; i < n; i++)
    {
        string w = dic[i];
        if (s.substr(start, w.length()) == w)
        {
            string temp = ans;
            if (ans != "")
            {

                temp += " ";
            }
            temp += w;
            wordBreak(s, start + w.length(), dic, n, temp);
        }
    }
}
int main()
{
    string s = "pineapplepenapple";

    string dic[] = {
        "apple", "pen", "applepen", "pine", "pineapple"};
    int n = 5;
    string ans = "";
    wordBreak(s, 0, dic, n, ans);
}