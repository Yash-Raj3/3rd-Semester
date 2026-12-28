#include <iostream>
using namespace std;

class HashTable
{
public:
    string *table;
    int *probes;
    int size;
    int count;
    int S;

    int prime(int n)
    {
        for (int i = n;; i++)
        {
            bool ok = true;

            for (int j = 2; j * j <= i; j++)
            {
                if (i % j == 0)
                {
                    ok = false;
                    break;
                }
            }

            if (ok)
                return i;
        }
    }

    int key(string s)
    {
        int sum = S;

        for (int i = 0; i < s.length(); i++)
            sum += (int)s[i];

        return sum;
    }

    int h1(int k)
    {
        return k % size;
    }

    int h2(int k)
    {
        return 7 - (k % 7);
    }

    void resize()
    {
        int oldSize = size;
        string *oldTable = table;
        int *oldProbes = probes;

        size = prime(2 * oldSize + 1);
        table = new string[size];
        probes = new int[size];

        for (int i = 0; i < size; i++)
        {
            table[i] = "";
            probes[i] = 0;
        }

        count = 0;

        for (int i = 0; i < oldSize; i++)
        {
            if (oldTable[i] != "")
                insert(oldTable[i]);
        }

        delete[] oldTable;
        delete[] oldProbes;
    }

    HashTable(int s)
    {
        size = 20;
        count = 0;
        S = s;

        table = new string[size];
        probes = new int[size];

        for (int i = 0; i < size; i++)
        {
            table[i] = "";
            probes[i] = 0;
        }
    }

    void insert(string word)
    {
        int k = key(word);
        int first = h1(k);
        int second = h2(k);

        for (int i = 0; i < size; i++)
        {
            int index = (first + i * second) % size;

            if (table[index] == "")
            {
                table[index] = word;
                probes[index] = i + 1;
                count++;

                if ((double)count / size > 0.7)
                    resize();

                return;
            }
        }
    }

    void search(string word)
    {
        int k = key(word);
        int first = h1(k);
        int second = h2(k);

        for (int i = 0; i < size; i++)
        {
            int index = (first + i * second) % size;

            if (table[index] == word)
            {
                cout << word << " found at index "
                     << index << endl;
                cout << "Probes: " << i + 1 << endl;
                return;
            }

            if (table[index] == "")
                break;
        }

        cout << word << " not memorized" << endl;
    }

    void display()
    {
        cout << "\nHash Table\n";

        for (int i = 0; i < size; i++)
        {
            if (table[i] != "")
            {
                cout << i << " : "
                     << table[i] << " Length: "
                     << table[i].length()
                     << " Probes: " << probes[i] << endl;
            }
        }

        cout << "Table Size: " << size << endl;
        cout << "Total Words: " << count << endl;
        cout << "Load Factor: "
             << (double)count / size << endl;
    }
};

void radixSort(string arr[], int n)
{
    int maxLen = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i].length() > maxLen)
            maxLen = arr[i].length();
    }

    for (int exp = 1; exp <= maxLen; exp *= 10)
    {
        string output[10];
        int count[10] = {0};

        for (int i = 0; i < n; i++)
        {
            int digit = (arr[i].length() / exp) % 10;
            count[digit]++;
        }

        for (int i = 1; i < 10; i++)
            count[i] += count[i - 1];

        for (int i = n - 1; i >= 0; i--)
        {
            int digit = (arr[i].length() / exp) % 10;
            output[--count[digit]] = arr[i];
        }

        for (int i = 0; i < n; i++)
            arr[i] = output[i];
    }
}

int main()
{
    int S;

    cout << "Enter sum of roll number digits: ";
    cin >> S;

    string words[10] =
        {
            "Kindness", "Politeness", "Understandable",
            "Empathy", "Knowledge", "Gratitude",
            "Patience", "Righteous", "Appreciate", "Easy"};

    radixSort(words, 10);

    cout << "Sorted Words:\n";

    for (int i = 0; i < 10; i++)
        cout << words[i] << endl;

    HashTable h(S);

    for (int i = 0; i < 10; i++)
        h.insert(words[i]);

    h.display();

    h.search("Empathy");
    h.search("Courage");

    return 0;
}