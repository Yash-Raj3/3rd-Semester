#include <iostream>
#include <string>
using namespace std;

class Parcel
{
public:
    int tracking;
    string sender;
    string city;
    int region;
};

// ================= PART 1: RADIX SORT =================

void radixSort(Parcel arr[], int n)
{
    Parcel *output = new Parcel[n];

    int exp = 1;

    for (int pass = 0; pass < 9; pass++)
    {
        int count[10] = {0};

        for (int i = 0; i < n; i++)
        {
            int digit = (arr[i].tracking / exp) % 10;
            count[digit]++;
        }

        for (int i = 1; i < 10; i++)
        {
            count[i] += count[i - 1];
        }

        for (int i = n - 1; i >= 0; i--)
        {
            int digit = (arr[i].tracking / exp) % 10;
            output[count[digit] - 1] = arr[i];
            count[digit]--;
        }

        for (int i = 0; i < n; i++)
        {
            arr[i] = output[i];
        }

        exp *= 10;
    }

    delete[] output;
}

// ================= PART 2: MERGE SORT =================

void merge(Parcel arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Parcel *L = new Parcel[n1];
    Parcel *R = new Parcel[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2)
    {
        if (L[i].region <= R[j].region)
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }

        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }

    delete[] L;
    delete[] R;
}

void mergeSort(Parcel arr[], int left, int right)
{
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    merge(arr, left, mid, right);
}

void display(Parcel arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i].tracking << " "
             << arr[i].sender << " "
             << arr[i].city << " "
             << arr[i].region << endl;
    }
}

int main()
{
    int n;

    cout << "Enter number of parcels: ";
    cin >> n;

    Parcel *arr = new Parcel[n];

    for (int i = 0; i < n; i++)
    {
        cout << "Enter Details For Parcel " << i + 1 << endl;
        cout << "Enter Tracking id: ";
        cin >> arr[i].tracking;
        cout << "Enter Sender Name: ";
        cin >> arr[i].sender;
        cout << "Enter City: ";
        cin >> arr[i].city;
        cout << "Enter Region: ";
        cin >> arr[i].region;
    }

    int choice;

    cout << "\n1. Sort by Tracking Number";
    cout << "\n2. Sort by Region Code";
    cout << "\nEnter choice: ";
    cin >> choice;

    if (choice == 1)
    {
        radixSort(arr, n);
        cout << "\nSorted by Tracking Number:\n";
    }
    else if (choice == 2)
    {
        mergeSort(arr, 0, n - 1);
        cout << "\nSorted by Region Code:\n";
    }
    else
    {
        cout << "Invalid choice";
        delete[] arr;
        return 0;
    }

    display(arr, n);

    delete[] arr;

    return 0;
}
