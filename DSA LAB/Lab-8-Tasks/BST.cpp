#include <iostream>
using namespace std;

class Node
{
public:
    int data;

    Node *left, *right;

    Node(int val)
    {
        left = right = NULL;
        data = val;
    }
};
Node *insert(Node *&root, int val)
{

    if (root == NULL)
    {
        return new Node(val);
    }
    if (val < root->data)
    {
        root->left = insert(root->left, val);
    }
    if (val > root->data)
    {
        root->right = insert(root->right, val);
    }
    return root;
}
bool search(Node *root, int val)
{
    if (root == NULL)
    {
        return false;
    }
    if (root->data == val)
    {
        return true;
    }
    if (val < root->data)
    {
        return search(root->left, val);
    }
    if (val > root->data)
    {
        return search(root->right, val);
    }
    return false;
}
void inorder(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}
void preorder(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}
void postorder(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}
Node *inorderS(Node *root)
{
    while (root != NULL && root->left != NULL)
    {
        root = root->left;
    }
    return root;
}
Node *deletion(Node *&root, int val)
{
    if (root == NULL)
    {
        return NULL;
    }
    if (val < root->data)
    {
        root->left = deletion(root->left, val);
    }
    else if (val > root->data)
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
            Node *IS = inorderS(root->right);
            root->data = IS->data;
            root->right = deletion(IS, root->data);
        }
    }
    return root;
}
Node *findMIn(Node *root)
{
    if (root == NULL)
    {
        return NULL;
    }
    while (root != NULL && root->left != NULL)
    {
        root = root->left;
    }
    return root;
}
Node *findMax(Node *root)
{
    if (root == NULL)
    {
        return NULL;
    }
    while (root != NULL && root->right != NULL)
    {
        root = root->right;
    }
    return root;
}
void levelOrder(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    Node *queue[100];
    int front = 0, rear = 0;
    queue[rear++] = root;
    queue[rear++] = NULL;

    while (front < rear)
    {
        Node *temp = queue[front++];
        if (temp == NULL)
        {
            if (front != rear)
            {
                cout << endl;
                queue[rear++] = NULL;
                continue;
            }
            else
            {
                break;
            }
        }
        cout << temp->data << " ";
        if (temp->left != NULL)
        {
            queue[rear++] = temp->left;
        }
        if (temp->right != NULL)
        {
            queue[rear++] = temp->right;
        }
    }
}

int Height(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    int HL = Height(root->left);
    int HR = Height(root->right);
    return 1 + HL + HR;
}

int leaf(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    if (root->left == NULL && root->right == NULL)
    {
        return 1;
    }
    return leaf(root->left) + leaf(root->right);
}
int Nodes(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }
    return 1 + Nodes(root->left) + Nodes(root->right);
}
bool IsFull(Node *root)
{
    if (root == NULL)
    {
        return true;
    }
    if (root->left == NULL && root->right == NULL)
    {
        return true;
    }
    if (root->left != NULL && root->right != NULL)
    {
        return true;
    }
    return false;
}
bool isComplete(Node *root)
{
    if (root == NULL)
    {
        return true;
    }
    Node *queue[100];
    int front = 0, rear = 0;
    bool flag = false;
    queue[rear++] = root;

    while (front < rear)
    {
        Node *temp = queue[front++];
        if (temp->left != NULL)
        {
            if (flag == true)
            {
                return false;
            }
            queue[rear++] = temp->left;
        }
        else
        {
            flag = true;
        }
        if (temp->right != NULL)
        {
            if (flag == true)
            {
                return false;
            }
            queue[rear++] = temp->right;
        }
        else
        {
            flag = true;
        }
    }
    return true;
}
void InRange(Node *root, int low, int high)
{
    if (root == NULL)
    {
        return;
    }
    if (root->data >= low)
    {
        InRange(root->left, low, high);
    }
    if (root->data >= low && root->data <= high)
    {
        cout << root->data << " ";
    }
    if (root->data <= high)
    {
        InRange(root->right, low, high);
    }
}
int main()
{
    int arr[]{2, 4, 5, 7, 8, 3, 10, 12, 34};
    Node *root = NULL;
    for (int i = 0; i < sizeof(arr) / 4; i++)
    {
        root = insert(root, arr[i]);
    }
    cout << "Inorder Travesal: ";
    inorder(root);
    cout << endl;
    cout << "Preorder Travesal: ";
    preorder(root);
    cout << endl;
    cout << "Postorder Travesal : ";
    postorder(root);
    cout << endl;
    cout << "Searching 5: ";
    if (search(root, 5))
    {
        cout << "Found!" << endl;
    }
    else
    {
        cout << "Not Found!" << endl;
    }

    cout << "Deleting 4: ";
    root = deletion(root, 4);
    cout << endl
         << "After Deletion: ";
    inorder(root);
    cout << endl;
    cout << "Minimum: " << findMIn(root)->data;
    cout << endl;
    levelOrder(root);
    cout << endl;
    cout << "Height: " << Height(root) << endl;
    cout << "Leaves: " << leaf(root) << endl;
    cout << "Nodes: " << Nodes(root) << endl;
    if (IsFull(root))
    {
        cout << "FULL BINARY TREE: YES " << endl;
    }
    else
    {
        cout << "FULL BINARY TREE: NO " << endl;
    }
    if (isComplete(root))
    {
        cout << "COMPLETE BINARY TREE: YES " << endl;
    }
    else
    {
        cout << "COMPLETE BINARY TREE: NO " << endl;
    }
    InRange(root, 4, 12);
}