#include <iostream>
using namespace std;
class Node
{
public:
    int val;
    Node *left;
    Node *right;
    int h;
    Node(int v)
    {
        val = v;
        right = NULL;
        left = NULL;
        h = 1;
    }
};
int H(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    return root->h;
}
void updateH(Node *root)
{
    root->h = 1 + max(H(root->left), H(root->right));
}
int BF(Node *root)
{
    return H(root->left) - H(root->right);
}
Node *rightRotation(Node *root)
{
    Node *x = root->left;
    Node *y = x->right;

    x->right = root;
    root->left = y;
    updateH(root);
    updateH(x);
    return x;
}
Node *leftRotation(Node *root)
{
    Node *x = root->right;
    Node *y = x->left;

    x->left = root;
    root->right = y;
    updateH(root);
    updateH(x);
    return x;
}

Node *insert(Node *root, int v)
{
    Node *newNode = new Node(v);
    if (root == NULL)
    {
        return newNode;
    }
    if (v < root->val)
    {
        root->left = insert(root->left, v);
    }
    if (v > root->val)
    {
        root->right = insert(root->right, v);
    }
    updateH(root);
    int bf = BF(root);
    if (bf > 1 && root->left->val > v)
    {
        return rightRotation(root);
    }
    if (bf < -1 && v > root->right->val)
    {
        return leftRotation(root);
    }
    if (bf > 1 && v > root->left->val)
    {
        root->left = leftRotation(root->left);
        return rightRotation(root);
    }
    if (bf < -1 && v < root->right->val)
    {
        root->right = rightRotation(root->right);
        return leftRotation(root);
    }
    return root;
}
bool isValid(Node *root)
{
    if (root == NULL)
    {
        return true;
    }
    int lh = H(root->left);
    int rh = H(root->right);
    if (abs(lh - rh) > 1)
    {
        return false;
    }
    return isValid(root->left) && isValid(root->right);
}
Node *inorderS(Node *root)
{
    while (root != NULL && root->left != NULL)
    {
        root = root->left;
    }
    return root;
}
Node *remove(Node *root, int v)
{

    if (root == NULL)
    {
        return NULL;
    }
    if (v < root->val)
    {
        root->left = remove(root->left, v);
    }
    else if (v > root->val)
    {
        root->right = remove(root->right, v);
    }
    else
    {
        if (root->left == NULL)
        {
            Node *temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL)
        {
            Node *temp = root->left;
            delete root;
            return temp;
        }
        else
        {
            Node *IS = inorderS(root->right);
            root->val = IS->val;
            root->right = remove(root->right, IS->val);
        }
    }
    updateH(root);
    int bf = BF(root);
    if (bf > 1 && BF(root->left) >= 0)
    {
        return rightRotation(root);
    }
    if (bf < -1 && BF(root->right) <= 0)
    {
        return leftRotation(root);
    }
    if (bf > 1 && BF(root->left) < 0)
    {
        root->left = leftRotation(root->left);
        return rightRotation(root);
    }
    if (bf < -1 && BF(root->right) > 0)
    {
        root->right = rightRotation(root->right);
        return leftRotation(root);
    }
    return root;
}