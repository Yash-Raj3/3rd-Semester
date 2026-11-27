#include <iostream>
using namespace std;

class Student
{
public:
    int id;
    char name[30];
    char department[30];
    float cgpa;
};

void merge(Student arr[], int l, int mid, int r)
{
    Student *temp = new Student[r - l + 1];

    int i = l;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= r)
    {
        if (arr[i].cgpa >= arr[j].cgpa)
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= r)
        temp[k++] = arr[j++];

    for (int i = 0; i < k; i++)
        arr[l + i] = temp[i];

    delete[] temp;
}

void mergeSort(Student arr[], int l, int r)
{
    if (l >= r)
        return;

    int mid = (l + r) / 2;

    mergeSort(arr, l, mid);
    mergeSort(arr, mid + 1, r);

    merge(arr, l, mid, r);
}

int main()
{
    const int n = 30;
    Student s[n];

    float dean, rector;

    cout << "Enter Dean List minimum CGPA: ";
    cin >> dean;

    cout << "Enter Rector List minimum CGPA: ";
    cin >> rector;

    Student data[n] = {
        {1, "Ali", "CS", 3.50},
        {2, "Ahmed", "SE", 3.90},
        {3, "Sara", "AI", 3.20},
        {4, "Hassan", "CS", 3.70},
        {5, "Ayesha", "SE", 3.90},
        {6, "Usman", "AI", 3.10},
        {7, "Zain", "CS", 3.60},
        {8, "Fatima", "SE", 3.40},
        {9, "Bilal", "AI", 3.80},
        {10, "Hira", "CS", 3.50},
        {11, "Daniyal", "SE", 4},
        {12, "Maham", "AI", 4},
        {13, "Hamza", "CS", 3.70},
        {14, "Noor", "SE", 3.20},
        {15, "Saad", "AI", 3.60},
        {16, "Laiba", "CS", 3.85},
        {17, "Omar", "SE", 3.10},
        {18, "Zoya", "AI", 3.75},
        {19, "Taha", "CS", 3.40},
        {20, "Mina", "SE", 3.95},
        {21, "Raza", "AI", 3.50},
        {22, "Anaya", "CS", 3.80},
        {23, "Zawar", "SE", 3.25},
        {24, "Taha Ali", "AI", 3.65},
        {25, "Abdullah", "CS", 3.30},
        {26, "Maqbool", "SE", 3.85},
        {27, "Khunais", "AI", 3.45},
        {28, "Yash", "CS", 3.75},
        {29, "Qasim", "SE", 3.55},
        {30, "Mahboor", "AI", 3.90}};

    for (int i = 0; i < n; i++)
        s[i] = data[i];

    mergeSort(s, 0, n - 1);

    cout << "\nMerit List\n";

    for (int i = 0; i < n; i++)
    {
        cout << s[i].id << " "
             << s[i].name << " "
             << s[i].department << " "
             << s[i].cgpa << " ";

        if (s[i].cgpa >= rector)
            cout << "Rector's List";
        else if (s[i].cgpa >= dean)
            cout << "Dean's List";
        else
            cout << "No Award";

        cout << endl;
    }

    return 0;
}