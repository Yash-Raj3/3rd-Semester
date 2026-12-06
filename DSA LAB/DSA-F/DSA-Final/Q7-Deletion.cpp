#include <iostream>
using namespace std;
class Node
{
public:
    int tid;
    int h;
    Node *left;
    Node *right;

    Node(int v)
    {
        tid = v;
        h = 1;
        left = right = NULL;
    }
};
int LL = 0, RR = 0, LR = 0;
int RL = 0;
int getHeight(Node *root)
{
    return root ? root->h : 0;
}
void update(Node *root)
{
    root->h = 1 + max(getHeight(root->left), getHeight(root->right));
}
int BF(Node *root)
{
    return getHeight(root->left) - getHeight(root->right);
}
Node *rightRotation(Node *root)
{
    Node *x = root->left;
    Node *y = x->right;

    x->right = root;
    root->left = y;

    update(root);
    update(x);
    return x;
}
Node *leftRotation(Node *root)
{
    Node *x = root->right;
    Node *y = x->left;

    x->left = root;
    root->right = y;

    update(root);
    update(x);
    return x;
}

Node *insert(Node *root, int v)
{
    Node *newNode = new Node(v);

    if (root == NULL)
    {
        return newNode;
    }
    if (v < root->tid)
    {
        root->left = insert(root->left, v);
    }
    else if (v > root->tid)
    {
        root->right = insert(root->right, v);
    }

    update(root);
    int bf = BF(root);

    if (bf > 1 && v < root->left->tid)
    {
        LL++;

        cout << "LL imbalance at " << root->tid << endl;
        return rightRotation(root);
    }
    if (bf < -1 && v > root->right->tid)
    {
        RR++;

        cout << "RR imbalance at " << root->tid << endl;
        return leftRotation(root);
    }
    if (bf > 1 && v > root->left->tid)
    {
        LR++;

        cout << "LR imbalance at " << root->tid << endl;
        root->left = leftRotation(root->left);
        return rightRotation(root);
    }
    if (bf < -1 && v < root->right->tid)
    {
        RL++;

        cout << "RL imbalance at " << root->tid << endl;
        root->right = rightRotation(root->right);
        return leftRotation(root);
    }

    return root;
}
Node *inoderS(Node *root)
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
    if (val < root->tid)
    {
        root->left = deletion(root->left, val);
    }
    else if (val > root->tid)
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
            Node *S = inoderS(root->right);
            root->tid = S->tid;
            root->right = deletion(root->right, S->tid);
        }
    }
    update(root);
    int bf = BF(root);

    if (bf > 1 && BF(root->left) >= 0)
    {
        LL++;

        cout << "LL imbalance at " << root->tid << endl;
        cout << "Right Rotation Performed" << endl;
        return rightRotation(root);
    }
    if (bf < -1 && BF(root->right) <= 0)
    {
        RR++;

        cout << "RR imbalance at " << root->tid << endl;
        cout << "Left Rotation Performed" << endl;
        return leftRotation(root);
    }
    if (bf > 1 && BF(root->left) < 0)
    {
        LR++;

        cout << "LR imbalance at " << root->tid << endl;
        cout << " Left Right Rotation Performed" << endl;
        root->left = leftRotation(root->left);
        return rightRotation(root);
    }
    if (bf < -1 && BF(root->right) > 0)
    {
        RL++;

        cout << "RL imbalance at " << root->tid << endl;
        cout << "Right Left Rotation Performed" << endl;
        root->right = rightRotation(root->right);
        return leftRotation(root);
    }
    return root;
}
void preOrder(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    cout << root->tid << " ";
    preOrder(root->left);
    preOrder(root->right);
}
void Balance(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    Balance(root->left);
    cout << "Node " << root->tid << ": " << BF(root) << endl;
    Balance(root->right);
}

int main()
{
    Node *root = NULL;
    int arr[] = {30, 20, 40, 10, 25, 50, 5};
    for (int i = 0; i < (sizeof(arr)) / (sizeof(arr[0])); i++)
    {
        root = insert(root, arr[i]);
    }
    cout << "Tree Height: " << getHeight(root) << endl;
    preOrder(root);
    cout << endl;

    root = deletion(root, 50);
    cout << endl;
    cout << "Tree Height: " << getHeight(root) << endl;
    preOrder(root);
    cout << endl;
}
