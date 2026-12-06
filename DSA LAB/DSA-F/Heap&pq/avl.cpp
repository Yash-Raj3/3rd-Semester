#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

class Node
{
public:
    Node *right;
    Node *left;
    int val;
    int h;
    Node(int val)
    {
        h = 1;
        left = right = NULL;
        this->val = val;
    }
};
int getHeight(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    return root->h;
}
int BF(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    return (getHeight(root->left) - getHeight(root->right));
}

void updateH(Node *root)
{
    root->h = 1 + max(getHeight(root->left), getHeight(root->right));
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

Node *insert(Node *&root, int val)
{
    if (root == NULL)
    {
        root = new Node(val);
        return root;
    }

    if (val < root->val)
    {
        root->left = insert(root->left, val);
    }
    if (val > root->val)
    {
        root->right = insert(root->right, val);
    }
    updateH(root);

    int bf = BF(root);

    if (bf > 1 && val < root->left->val)
    {
        return rightRotation(root);
    }
    if (bf < -1 && val > root->right->val)
    {
        return leftRotation(root);
    }
    if (bf > 1 && val > root->left->val)
    {
        root->left = leftRotation(root->left);
        return rightRotation(root);
    }
    if (bf < -1 && val < root->right->val)
    {
        root->right = rightRotation(root->right);
        return leftRotation(root);
    }
    return root;
}
void print(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    print(root->left);
    cout << root->val << " ";
    print(root->right);
}
void levelOrder(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    queue<Node *> q1;
    q1.push(root);
    q1.push(NULL);
    while (!q1.empty())
    {
        Node *temp = q1.front();
        q1.pop();
        if (temp == NULL)
        {
            if (!q1.empty())
            {
                cout << endl;
                q1.push(NULL);
                continue;
            }
            else
            {
                break;
            }
        }
        cout << temp->val << " ";
        if (temp->left != NULL)
        {
            q1.push(temp->left);
        }
        if (temp->right != NULL)
        {
            q1.push(temp->right);
        }
    }
}
Node *inorderS(Node *root)
{
    while (root != NULL && root->left != NULL)
    {
        root = root->left;
    }
    return root;
}
Node *deletion(Node *root, int val)
{
    if (root == NULL)
    {
        return NULL;
    }
    if (val < root->val)
    {
        root->left = deletion(root->left, val);
    }
    else if (val > root->val)
    {
        root->right = deletion(root->right, val);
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
            Node *S = inorderS(root->right);
            root->val = S->val;
            root->right = deletion(root->right, S->val);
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
bool Search(Node *root, int val)
{
    if (root == NULL)
    {
        return false;
    }
    if (val < root->val)
    {
        return Search(root->left, val);
    }
    else if (val > root->val)
    {
        return Search(root->right, val);
    }
    return true;
}
int main()
{
    int arr[] = {1, 4, 5, 6, 7, 9};
    Node *root = NULL;
    for (int i = 0; i < (sizeof(arr) / sizeof(arr[0])); i++)
    {
        root = insert(root, arr[i]);
    }
    levelOrder(root);
    cout << endl;
    if (Search(root, 5))
    {
        cout << "found" << endl;
    }
    else
    {
        cout << "Not Found!" << endl;
    }
    deletion(root, 5);
    levelOrder(root);
}
