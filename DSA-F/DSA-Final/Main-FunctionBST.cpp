#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *left, *right;

    Node(int v)
    {
        data = v;
        left = right = NULL;
    }
};
void rangeSearch(Node *root, int low, int high)
{
    if (root == NULL)
    {
        return;
    }

    if (root->data > low)
    {
        rangeSearch(root->left, low, high);
    }
    if (root->data >= low && root->data <= high)
    {
        cout << root->data << " ";
    }
    if (root->data < high)
    {
        rangeSearch(root->right, low, high);
    }
}
// int findfloor(Node *root, int key)
// {
//     if (root == NULL)
//     {
//         return -1;
//     }
//     if (root->data == key)
//     {
//         return key;
//     }
//     if (key > root->data)
//     {
//         return
//     }
// }
Node *findLCA(Node *root, int p, int q)
{

    if (root == NULL)
    {
        return NULL;
    }
    if (p < root->data && q < root->data)
    {
        return findLCA(root->left, p, q);
    }
    else if (p > root->data && q > root->data)
    {
        return findLCA(root->right, p, q);
    }
    else
    {
        return root;
    }
}

int findDepth(Node *root, int key)
{
    int depth = 0;
    Node *temp = root;
    while (root != NULL)
    {
        if (root->data == key)
        {
            return depth;
        }
        if (root->data > key)
        {
            root = root->left;
        }
        else if (root->data < key)
        {
            root = root->right;
        }
        depth++;
    }
    return -1;
}
void printpath(Node *root, int key)
{
    if (root == NULL)
    {
        return;
    }
    cout << root->data << " ";
    if (root->data > key)
    {
        printpath(root->left, key);
    }
    else if (root->data < key)
    {
        printpath(root->right, key);
    }
}
bool isValidBST(Node *root, Node *min, Node *max)
{
    if (root == NULL)
    {
        return true;
    }
    if (min != NULL && root->data <= min->data)
    {
        return false;
    }
    if (max != NULL && root->data >= max->data)
    {
        return false;
    }

    return isValidBST(root->left, min, root) && isValidBST(root->right, root, max);
}

int main()
{
}
