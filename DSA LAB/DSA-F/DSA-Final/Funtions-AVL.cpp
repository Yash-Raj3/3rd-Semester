#include <iostream>
using namespace std;

class Node
{
public:
    Node *left, *right;
    int val;
    int height;
    int freq;
    Node(int val)
    {
        this->val = val;
        height = 1;
        left = right = NULL;
        freq = 0;
    }
};
// Q9 return height if valid else -1
int isValidAVL(Node *root)
{

    if (root == NULL)
    {
        return -1;
    }

    int lh = isValidAVL(root->left);
    if (lh == -1)
    {
        return -1;
    }
    int rh = isValidAVL(root->right);
    if (rh == -1)
    {
        return -1;
    }

    if (abs(lh - rh) > 1)
    {
        return -1;
    }

    return 1 + max(lh, rh);
}
