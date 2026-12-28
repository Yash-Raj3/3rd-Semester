#include <iostream>
using namespace std;

class Course
{
public:
    string code;
    string names[10];
    int count;
};

class Node
{
public:
    Course data;
    Node *next;

    Node(Course c)
    {
        data = c;
        next = NULL;
    }
};

class HashTable
{
public:
    Node **table;
    int size;
    int total;

    int hash(string s)
    {
        int sum = 0;

        for (int i = 0; i < s.length(); i++)
        {
            if (s[i] >= '0' && s[i] <= '9')
                sum += s[i] - '0';
        }

        return sum % size;
    }

    bool isPrime(int n)
    {
        if (n < 2)
            return false;

        for (int i = 2; i * i <= n; i++)
        {
            if (n % i == 0)
                return false;
        }

        return true;
    }

    int nextPrime(int n)
    {
        while (!isPrime(n))
            n++;

        return n;
    }

    void resize()
    {
        Node **old = table;
        int oldSize = size;

        size = nextPrime(2 * oldSize + 1);

        table = new Node *[size];

        for (int i = 0; i < size; i++)
            table[i] = NULL;

        total = 0;

        for (int i = 0; i < oldSize; i++)
        {
            Node *temp = old[i];

            while (temp != NULL)
            {
                insert(temp->data);
                temp = temp->next;
            }
        }

        for (int i = 0; i < oldSize; i++)
        {
            Node *temp = old[i];

            while (temp != NULL)
            {
                Node *t = temp;
                temp = temp->next;
                delete t;
            }
        }

        delete[] old;
    }

    HashTable()
    {
        size = 7;
        total = 0;

        table = new Node *[size];

        for (int i = 0; i < size; i++)
            table[i] = NULL;
    }

    void insert(Course c)
    {
        int index = hash(c.code);

        Node *n = new Node(c);

        if (table[index] == NULL)
            table[index] = n;
        else
        {
            Node *temp = table[index];

            while (temp->next != NULL)
                temp = temp->next;

            temp->next = n;
        }

        total++;

        if ((double)total / size > 0.7)
            resize();
    }

    void display()
    {
        for (int i = 0; i < size; i++)
        {
            cout << "\nIndex " << i << ": ";

            Node *temp = table[i];
            int nodes = 0;

            while (temp != NULL)
            {
                cout << "\nCourse: " << temp->data.code;

                for (int j = 0; j < temp->data.count; j++)
                    cout << " " << temp->data.names[j];

                cout << " Students: " << temp->data.count;

                nodes++;
                temp = temp->next;
            }

            if (nodes == 0)
                cout << "Empty";

            cout << "\nNodes: " << nodes << endl;
        }

        cout << "\nTable Size: " << size << endl;
        cout << "Total Courses: " << total << endl;
        cout << "Load Factor: " << (double)total / size << endl;
    }
};

int partition(Course arr[], int low, int high)
{
    int pivot = arr[high].count;
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j].count <= pivot)
        {
            i++;

            Course t = arr[i];
            arr[i] = arr[j];
            arr[j] = t;
        }
    }

    Course t = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = t;

    return i + 1;
}

void quickSort(Course arr[], int low, int high)
{
    if (low < high)
    {
        int p = partition(arr, low, high);

        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

int main()
{
    Course c[6];

    c[0].code = "CS1001";
    c[0].count = 2;
    c[0].names[0] = "Ali";
    c[0].names[1] = "Maria";

    c[1].code = "CS102";
    c[1].count = 1;
    c[1].names[0] = "Hassan";

    c[2].code = "CS103";
    c[2].count = 2;
    c[2].names[0] = "Basheer";
    c[2].names[1] = "Kamran";

    c[3].code = "CS104";
    c[3].count = 3;
    c[3].names[0] = "Abdullah";
    c[3].names[1] = "Ayesha";
    c[3].names[2] = "Sana";

    c[4].code = "CS105";
    c[4].count = 4;
    c[4].names[0] = "Fatima";
    c[4].names[1] = "Saleem";
    c[4].names[2] = "Saif";
    c[4].names[3] = "Aftab";

    c[5].code = "CS502";
    c[5].count = 2;
    c[5].names[0] = "Talha";
    c[5].names[1] = "Khalid";

    quickSort(c, 0, 5);

    HashTable h;

    for (int i = 0; i < 6; i++)
        h.insert(c[i]);

    h.display();

    return 0;
}