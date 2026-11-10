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
    if (val == -1)
        return NULL;

    return new Node(val);
}

void preorder(Node *root)
{
    if (root == NULL)
        return;

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node *root)
{
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void postorder(Node *root)
{
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

void levelorder(Node *root)
{
    if (root == NULL)
        return;

    Node *q[100];
    int front = 0, rear = 0;

    q[rear++] = root;

    while (front < rear)
    {
        Node *temp = q[front++];

        cout << temp->data << " ";

        if (temp->left != NULL)
            q[rear++] = temp->left;

        if (temp->right != NULL)
            q[rear++] = temp->right;
    }
}

int countNodes(Node *root)
{
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left) + countNodes(root->right);
}

int countLeaves(Node *root)
{
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return countLeaves(root->left) + countLeaves(root->right);
}

int height(Node *root)
{
    if (root == NULL)
        return -1;

    int left = height(root->left);
    int right = height(root->right);

    if (left > right)
        return left + 1;

    return right + 1;
}

bool isFull(Node *root)
{
    if (root == NULL)
        return true;

    if (root->left == NULL && root->right == NULL)
        return true;

    if (root->left != NULL && root->right != NULL)
        return isFull(root->left) && isFull(root->right);

    return false;
}

bool isComplete(Node *root)
{
    if (root == NULL)
        return true;

    Node *q[100];
    int front = 0, rear = 0;
    bool flag = false;

    q[rear++] = root;

    while (front < rear)
    {
        Node *temp = q[front++];

        if (temp->left != NULL)
        {
            if (flag == true)
                return false;

            q[rear++] = temp->left;
        }
        else
        {
            flag = true;
        }

        if (temp->right != NULL)
        {
            if (flag == true)
                return false;

            q[rear++] = temp->right;
        }
        else
        {
            flag = true;
        }
    }

    return true;
}

void analyze(Node *root)
{
    cout << "\nPreorder: ";
    preorder(root);

    cout << "\nInorder: ";
    inorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << "\nLevelorder: ";
    levelorder(root);

    cout << "\nTotal Nodes: " << countNodes(root);
    cout << "\nLeaf Nodes: " << countLeaves(root);
    cout << "\nHeight: " << height(root);

    cout << "\nFull: " << (isFull(root) ? "Yes" : "No");
    cout << "\nComplete: " << (isComplete(root) ? "Yes" : "No");

    cout << "\n-------------------------\n";
}

int main()
{

    Node *A = createNode(1);

    A->left = createNode(2);
    A->right = createNode(3);

    A->left->left = createNode(4);
    A->left->right = createNode(5);

    A->right->left = createNode(6);

    cout << "\nCHART A\n";
    analyze(A);

    Node *B = createNode(1);

    B->left = createNode(2);
    B->right = createNode(3);

    B->left->left = createNode(4);
    B->left->right = createNode(5);

    B->right->right = createNode(7);

    cout << "\nCHART B\n";
    analyze(B);

    Node *C = createNode(1);

    C->left = createNode(2);
    C->right = createNode(3);

    C->left->left = createNode(4);
    C->left->right = createNode(5);

    C->right->left = createNode(6);
    C->right->right = createNode(7);

    cout << "\nCHART C\n";
    analyze(C);
}