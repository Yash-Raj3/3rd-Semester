#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *left, *right;

    Node(int val)
    {
        data = val;
        left = right = NULL;
    }
};

Node *createNode(int val)
{
    return new Node(val);
}

bool isBST(Node *root, int minVal, int maxVal)
{
    if (root == NULL)
        return true;

    if (root->data <= minVal || root->data >= maxVal)
        return false;

    return isBST(root->left, minVal, root->data) &&
           isBST(root->right, root->data, maxVal);
}

int inorderSuccessor(Node *root, int key)
{
    int ans = -1;

    while (root != NULL)
    {
        if (root->data > key)
        {
            ans = root->data;
            root = root->left;
        }
        else
        {
            root = root->right;
        }
    }

    return ans;
}

void kthSmallest(Node *root, int k, int &count, int &ans)
{
    if (root == NULL || count >= k)
        return;

    kthSmallest(root->left, k, count, ans);

    count++;

    if (count == k)
    {
        ans = root->data;
        return;
    }

    kthSmallest(root->right, k, count, ans);
}

void printKth(Node *root, int k)
{
    int count = 0;
    int ans = -1;

    kthSmallest(root, k, count, ans);

    if (count < k)
        cout << "Out of range";
    else
        cout << ans;
}

int main()
{

    Node *A = createNode(50);

    A->left = createNode(30);
    A->right = createNode(70);

    A->left->left = createNode(20);
    A->left->right = createNode(40);

    A->right->left = createNode(60);
    A->right->right = createNode(80);

    Node *B = createNode(50);

    B->left = createNode(30);
    B->right = createNode(70);

    B->left->left = createNode(20);
    B->left->right = createNode(60);

    B->right->left = createNode(40);
    B->right->right = createNode(80);

    cout << "Tree A: ";

    if (isBST(A, -999999, 999999))
        cout << "VALID BST";
    else
        cout << "CORRUPTED";

    cout << "\nTree B: ";

    if (isBST(B, -999999, 999999))
        cout << "VALID BST";
    else
        cout << "CORRUPTED";

    if (isBST(A, -999999, 999999))
    {
        cout << "\n\nSuccessor(40): ";

        int ans = inorderSuccessor(A, 40);

        if (ans == -1)
            cout << "None";
        else
            cout << ans;

        cout << "\nSuccessor(60): ";
        ans = inorderSuccessor(A, 60);

        if (ans == -1)
            cout << "None";
        else
            cout << ans;

        cout << "\nSuccessor(30): ";
        ans = inorderSuccessor(A, 30);

        if (ans == -1)
            cout << "None";
        else
            cout << ans;

        cout << "\nSuccessor(80): ";
        ans = inorderSuccessor(A, 80);

        if (ans == -1)
            cout << "None";
        else
            cout << ans;

        cout << "\n\n3rd smallest: ";
        printKth(A, 3);

        cout << "\n7th smallest: ";
        printKth(A, 7);

        cout << "\n8th smallest: ";
        printKth(A, 8);
    }
}