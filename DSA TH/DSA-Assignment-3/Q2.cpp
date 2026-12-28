#include <iostream>
using namespace std;

class Node
{
public:
    string model;
    int selling;
    int purchase;
    int height;
    Node *left;
    Node *right;

    Node(string m, int s, int p)
    {
        model = m;
        selling = s;
        purchase = p;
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

    bool smaller(int s1, string m1, int s2, string m2)
    {
        if (s1 != s2)
            return s1 < s2;

        return m1 < m2;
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

    Node *insertNode(Node *n, string m, int s, int p)
    {
        if (n == NULL)
            return new Node(m, s, p);

        if (smaller(s, m, n->selling, n->model))
            n->left = insertNode(n->left, m, s, p);

        else
            n->right = insertNode(n->right, m, s, p);

        n->height = 1 + maximum(height(n->left), height(n->right));

        int b = balance(n);

        if (b > 1 && smaller(s, m, n->left->selling, n->left->model))
        {
            cout << "LL Rotation\n";
            return rightRotate(n);
        }

        if (b < -1 && !smaller(s, m, n->right->selling, n->right->model))
        {
            cout << "RR Rotation\n";
            return leftRotate(n);
        }

        if (b > 1 && !smaller(s, m, n->left->selling, n->left->model))
        {
            cout << "LR Rotation\n";
            n->left = leftRotate(n->left);
            return rightRotate(n);
        }

        if (b < -1 && smaller(s, m, n->right->selling, n->right->model))
        {
            cout << "RL Rotation\n";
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

    Node *deleteNode(Node *n, int s)
    {
        if (n == NULL)
            return n;

        if (s < n->selling)
            n->left = deleteNode(n->left, s);

        else if (s > n->selling)
            n->right = deleteNode(n->right, s);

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

            n->model = t->model;
            n->selling = t->selling;
            n->purchase = t->purchase;

            n->right = deleteNode(n->right, t->selling);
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

    void displayRange(Node *n, int low, int high)
    {
        if (n == NULL)
            return;

        if (n->selling > low)
            displayRange(n->left, low, high);

        if (n->selling >= low && n->selling <= high)
        {
            cout << n->model << " "
                 << n->selling << " "
                 << n->purchase << endl;
        }

        if (n->selling < high)
            displayRange(n->right, low, high);
    }

    void display(Node *n, int &count)
    {
        if (n == NULL)
            return;

        display(n->left, count);

        cout << n->model << " Selling: "
             << n->selling << " Purchase: "
             << n->purchase << " Height: "
             << n->height << " BF: "
             << balance(n) << endl;

        count++;

        display(n->right, count);
    }

    int deleteAll(Node *&n, int s)
    {
        if (n == NULL)
            return 0;

        int count = 0;

        count += deleteAll(n->left, s);
        count += deleteAll(n->right, s);

        if (n->selling == s)
        {
            n = deleteNode(n, s);
            count++;
        }

        return count;
    }

    AVL()
    {
        root = NULL;
    }

    void insert(string m, int s, int p)
    {
        if (p > s)
        {
            cout << "Rejected: Purchase price greater than selling price\n";
            return;
        }

        if (duplicate(root, m, s))
        {
            cout << "Rejected: Duplicate record\n";
            return;
        }

        root = insertNode(root, m, s, p);
    }

    bool duplicate(Node *n, string m, int s)
    {
        if (n == NULL)
            return false;

        if (n->selling == s && n->model == m)
            return true;

        return duplicate(n->left, m, s) ||
               duplicate(n->right, m, s);
    }

    void rangeSearch(int low, int high)
    {
        if (low > high)
        {
            int t = low;
            low = high;
            high = t;
        }

        displayRange(root, low, high);
    }

    void removePrice(int s)
    {
        int count = deleteAll(root, s);

        if (count == 0)
            cout << "Not found\n";
        else
            cout << count << " records deleted\n";
    }

    void display()
    {
        int count = 0;

        display(root, count);

        cout << "Total records: " << count << endl;
        cout << "Tree height: " << height(root) << endl;
    }
};

int main()
{
    AVL a;

    a.insert("Dell", 150000, 120000);
    a.insert("HP", 100000, 80000);
    a.insert("Lenovo", 200000, 170000);
    a.insert("Asus", 50000, 40000);
    a.insert("Acer", 125000, 100000);
    a.insert("Apple", 250000, 220000);
    a.insert("MSI", 175000, 150000);
    a.insert("Samsung", 75000, 60000);
    a.insert("Toshiba", 300000, 250000);
    a.insert("Fujitsu", 100000, 85000);
    a.insert("Razer", 225000, 200000);
    a.insert("LG", 275000, 240000);

    a.insert("Dell", 150000, 110000);
    a.insert("Test", 90000, 100000);

    cout << "\nOriginal Tree\n";
    a.display();

    cout << "\nRange Search\n";
    a.rangeSearch(200000, 100000);

    cout << "\nDeletion\n";
    a.removePrice(100000);

    a.display();

    return 0;
}