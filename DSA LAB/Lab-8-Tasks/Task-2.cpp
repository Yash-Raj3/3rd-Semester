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
        cout << "Patient Not Found" << endl;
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
        if (root->left == NULL && root->right == NULL)
        {
            cout << "Leaf" << endl;
            delete root;
            return NULL;
        }
        else if (root->left == NULL || root->right == NULL)
        {
            cout << "One child" << endl;
            if (root->right == NULL)
            {
                Node *temp = root->left;
                delete root;
                return temp;
            }
            else if (root->left == NULL)
            {
                Node *temp = root->right;
                delete root;
                return temp;
            }
        }
        else
        {
            Node *IS = inorderS(root->right);
            cout << "Two children (Replaced by successor " << IS->data << ") " << endl;
            root->data = IS->data;
            root->right = deletion(IS, root->data);
        }
    }
    return root;
}
Node *inorderPre(Node *root)
{
    while (root != NULL && root->right != NULL)
    {
        root = root->right;
    }
    return root;
}
Node *deletionWithpre(Node *&root, int val)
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
        if (root->left == NULL && root->right == NULL)
        {
            cout << "Leaf" << endl;
            delete root;
            return NULL;
        }
        else if (root->left == NULL || root->right == NULL)
        {
            cout << "One child" << endl;
            if (root->right == NULL)
            {
                Node *temp = root->left;
                delete root;
                return temp;
            }
            else if (root->left == NULL)
            {
                Node *temp = root->right;
                delete root;
                return temp;
            }
        }
        else
        {
            Node *IP = inorderPre(root->left);
            cout << "Two children (Replaced by successor " << IP->data << ") " << endl;
            root->data = IP->data;
            root->left = deletion(root->left, IP->data);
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
int main()
{
    Node *root = NULL;
    Node *root1 = NULL;

    cout << "Enter Patients IDs inorder (0 to Exit)" << endl;
    int i = 1;
    while (true)
    {
        int id;
        cout << "Enter Patient Id " << i << ": ";
        cin >> id;
        if (id == 0)
        {
            break;
        }
        root = insert(root, id);
        root1 = insert(root1, id);

        i++;
    }
    cout << "Initial PreOrder: ";
    preorder(root);
    cout << endl;
    int n;
    cout << "Enter Patient ID to Discharge: ";
    cin >> n;
    if (search(root, n))
    {
        cout << "---Inorder Successor---" << endl;
        root = deletion(root, n);
        cout << "PreOrder: ";
        preorder(root);
        cout << endl;
        cout << "InOrder: ";
        inorder(root);
        cout << endl;
        cout << "---Inorder Predecessor---" << endl;
        root = deletionWithpre(root1, n);
        cout << "PreOrder: ";
        preorder(root1);
        cout << endl;
        cout << "InOrder: ";
        inorder(root1);
        cout << endl;
    }
    else
    {
        cout << "Patient Not found!";
    }
}
