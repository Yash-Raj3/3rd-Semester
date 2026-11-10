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
void display()
{
    cout << "1.Register Applicant\n2.Search applicant\n3.Display sorted list\n4.Exit\nEnter Your Choice: ";
}
int main()
{
    int choice = 0;
    Node *root = NULL;
    int regID;
    while (choice != 4)
    {
        display();
        cin >> choice;
        switch (choice)
        {
        case 1:

            cout << "Enter Id: ";
            cin >> regID;
            if (search(root, regID))
            {
                cout << "Duplicate roll Number " << regID << " Ignored!" << endl;
            }
            else
            {
                root = insert(root, regID);
            }

            break;
        case 2:
            cout << "Enter ID to Search: ";
            cin >> regID;
            if (search(root, regID))
            {
                inorder(root);
                cout << "Found!" << endl;
            }
            else
            {
                inorder(root);
                cout << "Not Found" << endl;
            }
            break;
        case 3:
            cout << "Sorted Display: ";
            inorder(root);
            cout << endl;
            break;
        case 4:
            cout << "Exiting....." << endl;
            return 0;

        default:
            cout << "Invalid Choice!" << endl;
        }
    }
}