#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    int height;
    Node *left;
    Node *right;

    Node(int x)
    {
        data = x;
        height = 1;
        left = right = NULL;
    }
};

class AVL
{
public:
    Node *root;

    int height(Node *n)
    {
        if (n == NULL)
            return 0;

        return n->height;
    }

    int balance(Node *n)
    {
        if (n == NULL)
            return 0;

        return height(n->left) - height(n->right);
    }

    int maximum(int a, int b)
    {
        return a > b ? a : b;
    }

    Node *rightRotate(Node *y)
    {
        Node *x = y->left;
        Node *t = x->right;

        x->right = y;
        y->left = t;

        y->height = 1 + maximum(height(y->left), height(y->right));
        x->height = 1 + maximum(height(x->left), height(x->right));

        return x;
    }

    Node *leftRotate(Node *x)
    {
        Node *y = x->right;
        Node *t = y->left;

        y->left = x;
        x->right = t;

        x->height = 1 + maximum(height(x->left), height(x->right));
        y->height = 1 + maximum(height(y->left), height(y->right));

        return y;
    }

    Node *insert(Node *n, int x)
    {
        if (n == NULL)
            return new Node(x);

        if (x < n->data)
            n->left = insert(n->left, x);
        else if (x > n->data)
            n->right = insert(n->right, x);
        else
            return n;

        n->height = 1 + maximum(height(n->left), height(n->right));

        int b = balance(n);

        if (b > 1 && x < n->left->data)
        {
            cout << "LL Rotation at " << n->data << endl;
            return rightRotate(n);
        }

        if (b < -1 && x > n->right->data)
        {
            cout << "RR Rotation at " << n->data << endl;
            return leftRotate(n);
        }

        if (b > 1 && x > n->left->data)
        {
            cout << "LR Rotation at " << n->data << endl;
            n->left = leftRotate(n->left);
            return rightRotate(n);
        }

        if (b < -1 && x < n->right->data)
        {
            cout << "RL Rotation at " << n->data << endl;
            n->right = rightRotate(n->right);
            return leftRotate(n);
        }

        return n;
    }

    Node *minimum(Node *n)
    {
        while (n->left != NULL)
            n = n->left;

        return n;
    }

    Node *remove(Node *n, int x)
    {
        if (n == NULL)
            return n;

        if (x < n->data)
            n->left = remove(n->left, x);

        else if (x > n->data)
            n->right = remove(n->right, x);

        else
        {
            if (n->left == NULL)
            {
                Node *t = n->right;
                delete n;
                return t;
            }

            if (n->right == NULL)
            {
                Node *t = n->left;
                delete n;
                return t;
            }

            Node *t = minimum(n->right);

            n->data = t->data;

            n->right = remove(n->right, t->data);
        }

        n->height = 1 + maximum(height(n->left), height(n->right));

        int b = balance(n);

        if (b > 1 && balance(n->left) >= 0)
            return rightRotate(n);

        if (b > 1 && balance(n->left) < 0)
        {
            n->left = leftRotate(n->left);
            return rightRotate(n);
        }

        if (b < -1 && balance(n->right) <= 0)
            return leftRotate(n);

        if (b < -1 && balance(n->right) > 0)
        {
            n->right = rightRotate(n->right);
            return leftRotate(n);
        }

        return n;
    }

    void inorder(Node *n)
    {
        if (n == NULL)
            return;

        inorder(n->left);
        cout << n->data << " ";
        inorder(n->right);
    }

    void preorder(Node *n)
    {
        if (n == NULL)
            return;

        cout << n->data << " ";
        preorder(n->left);
        preorder(n->right);
    }

    void postorder(Node *n)
    {
        if (n == NULL)
            return;

        postorder(n->left);
        postorder(n->right);
        cout << n->data << " ";
    }

    void levelorder(Node *n)
    {
        if (n == NULL)
            return;

        Node *q[100];
        int front = 0, rear = 0;

        q[rear++] = n;

        while (front < rear)
        {
            Node *t = q[front++];

            cout << t->data << " ";

            if (t->left != NULL)
                q[rear++] = t->left;

            if (t->right != NULL)
                q[rear++] = t->right;
        }
    }

    void show(Node *n, int space)
    {
        if (n == NULL)
            return;

        space += 5;

        show(n->right, space);

        for (int i = 5; i < space; i++)
            cout << " ";

        cout << n->data << "(" << balance(n) << ")" << endl;

        show(n->left, space);
    }

    AVL()
    {
        root = NULL;
    }

    void insert(int x)
    {
        root = insert(root, x);
    }

    void remove(int x)
    {
        root = remove(root, x);
    }

    void display()
    {
        show(root, 0);
    }

    void traversals()
    {
        cout << "\nInorder: ";
        inorder(root);

        cout << "\nPreorder: ";
        preorder(root);

        cout << "\nPostorder: ";
        postorder(root);

        cout << "\nLevelorder: ";
        levelorder(root);

        cout << endl;
    }
};

int main()
{
    AVL a;

    int arr[] =
        {
            45, 25, 65, 15, 35, 55, 75,
            10, 20, 30, 40, 50, 60, 80,
            5, 8, 7, 27, 26, 6};

    for (int i = 0; i < 20; i++)
    {
        cout << "\nInsert: " << arr[i] << endl;
        a.insert(arr[i]);
        a.display();
    }

    int del[] = {80, 75, 65, 55, 45, 35};

    for (int i = 0; i < 6; i++)
    {
        cout << "\nDelete: " << del[i] << endl;
        a.remove(del[i]);
        a.display();
    }

    a.traversals();

    return 0;
}