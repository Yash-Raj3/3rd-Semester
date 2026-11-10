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

Node *insert(Node *root, int val)
{
    if (root == NULL)
        return new Node(val);

    if (val < root->data)
        root->left = insert(root->left, val);

    else if (val > root->data)
        root->right = insert(root->right, val);

    return root;
}

int countNodes(Node *root)
{
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left) + countNodes(root->right);
}

void rangeSearch(Node *root, int low, int high, int &visited)
{
    if (root == NULL)
        return;

    visited++;

    if (root->data >= low)
        rangeSearch(root->left, low, high, visited);

    if (root->data >= low && root->data <= high)
        cout << root->data << " ";

    if (root->data <= high)
        rangeSearch(root->right, low, high, visited);
}

int findMin(Node *root)
{
    if (root == NULL)
        return -1;

    while (root->left != NULL)
        root = root->left;

    return root->data;
}

int findMax(Node *root)
{
    if (root == NULL)
        return -1;

    while (root->right != NULL)
        root = root->right;

    return root->data;
}

int floorPrice(Node *root, int x)
{
    int ans = -1;

    while (root != NULL)
    {
        if (root->data == x)
            return root->data;

        if (root->data < x)
        {
            ans = root->data;
            root = root->right;
        }
        else
        {
            root = root->left;
        }
    }

    return ans;
}

int ceilPrice(Node *root, int x)
{
    int ans = -1;

    while (root != NULL)
    {
        if (root->data == x)
            return root->data;

        if (root->data > x)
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

int main()
{
    Node *root = NULL;

    int arr[] = {1500, 800, 2500, 500, 1000,
                 2000, 3500, 750, 1200, 3000};

    for (int i = 0; i < 10; i++)
    {
        root = insert(root, arr[i]);
    }

    int visited = 0;

    cout << "Range [1000, 2500]: ";

    rangeSearch(root, 1000, 2500, visited);

    cout << "\nVisited Nodes: " << visited;
    cout << "\nTotal Nodes: " << countNodes(root);

    cout << "\nCheapest: " << findMin(root);
    cout << "\nMost Expensive: " << findMax(root);

    int f = floorPrice(root, 1800);
    int c = ceilPrice(root, 1800);

    cout << "\nFloor(1800): ";
    if (f == -1)
        cout << "None";
    else
        cout << f;

    cout << "\nCeil(1800): ";
    if (c == -1)
        cout << "None";
    else
        cout << c;

    f = floorPrice(root, 400);
    c = ceilPrice(root, 3600);

    cout << "\nFloor(400): ";
    if (f == -1)
        cout << "None";
    else
        cout << f;

    cout << "\nCeil(3600): ";
    if (c == -1)
        cout << "None";
    else
        cout << c;

    return 0;
}