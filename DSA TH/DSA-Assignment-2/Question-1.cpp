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

class BST
{
public:
    Node *root;

    BST()
    {
        root = NULL;
    }
    Node *insert(Node *r, int key)
    {
        if (r == NULL)
            return new Node(key);

        if (key < r->data)
            r->left = insert(r->left, key);
        else if (key > r->data)
            r->right = insert(r->right, key);

        return r;
    }

    bool search(Node *r, int key)
    {
        if (r == NULL)
            return false;

        if (r->data == key)
            return true;

        if (key < r->data)
            return search(r->left, key);

        return search(r->right, key);
    }

    Node *findMinNode(Node *r)
    {
        while (r != NULL && r->left != NULL)
            r = r->left;

        return r;
    }

    Node *findMaxNode(Node *r)
    {
        while (r != NULL && r->right != NULL)
            r = r->right;

        return r;
    }

    Node *deleteNode(Node *r, int key)
    {
        if (r == NULL)
            return NULL;

        if (key < r->data)
            r->left = deleteNode(r->left, key);

        else if (key > r->data)
            r->right = deleteNode(r->right, key);

        else
        {
            if (r->left == NULL)
            {
                Node *temp = r->right;
                delete r;
                return temp;
            }

            if (r->right == NULL)
            {
                Node *temp = r->left;
                delete r;
                return temp;
            }

            Node *temp = findMinNode(r->right);
            r->data = temp->data;
            r->right = deleteNode(r->right, temp->data);
        }

        return r;
    }

    int height(Node *r)
    {
        if (r == NULL)
            return -1;

        int l = height(r->left);
        int h = height(r->right);

        return 1 + (l > h ? l : h);
    }

    Node *successor(Node *r, int key)
    {
        Node *current = r;
        Node *ans = NULL;

        while (current != NULL)
        {
            if (key < current->data)
            {
                ans = current;
                current = current->left;
            }
            else if (key > current->data)
            {
                current = current->right;
            }
            else
            {
                if (current->right != NULL)
                    return findMinNode(current->right);

                return ans;
            }
        }

        return NULL;
    }

    void inorder(Node *r)
    {
        if (r == NULL)
            return;

        inorder(r->left);
        cout << r->data << " ";
        inorder(r->right);
    }

    void insert(int key)
    {
        root = insert(root, key);
    }

    bool search(int key)
    {
        return search(root, key);
    }

    void deleteKey(int key)
    {
        root = deleteNode(root, key);
    }

    int findMin()
    {
        Node *temp = findMinNode(root);

        if (temp == NULL)
            return -1;

        return temp->data;
    }

    int findMax()
    {
        Node *temp = findMaxNode(root);

        if (temp == NULL)
            return -1;

        return temp->data;
    }

    int height()
    {
        return height(root);
    }

    int inorderSuccessor(int key)
    {
        Node *temp = successor(root, key);

        if (temp == NULL)
            return -1;

        return temp->data;
    }

    void display()
    {
        inorder(root);
        cout << endl;
    }
};

int main()
{
    BST tree;

    int arr[] = {10, 20, 30, 40, 50, 25};

    for (int i = 0; i < 6; i++)
        tree.insert(arr[i]);

    cout << "Inorder: ";
    tree.display();

    cout << "Search 30: " << tree.search(30) << endl;
    cout << "Minimum: " << tree.findMin() << endl;
    cout << "Maximum: " << tree.findMax() << endl;
    cout << "Height: " << tree.height() << endl;
    cout << "Successor of 25: " << tree.inorderSuccessor(25) << endl;

    tree.deleteKey(30);

    cout << "After deletion: ";
    tree.display();
}
