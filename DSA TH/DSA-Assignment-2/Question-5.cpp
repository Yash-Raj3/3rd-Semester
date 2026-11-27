#include <iostream>
using namespace std;

class Job
{
public:
    char name[10];
    int priority;
    int arrival;
};

class PriorityQueue
{
public:
    Job arr[100];
    int size;
    int count;
    PriorityQueue()
    {
        size = 0;
        count = 0;
    }

    bool smaller(Job a, Job b)
    {
        if (a.priority < b.priority)
            return true;

        if (a.priority == b.priority && a.arrival < b.arrival)
            return true;

        return false;
    }

    void swap(Job &a, Job &b)
    {
        Job temp = a;
        a = b;
        b = temp;
    }

    void up(int i)
    {
        while (i > 0)
        {
            int p = (i - 1) / 2;

            if (smaller(arr[i], arr[p]))
            {
                swap(arr[i], arr[p]);
                i = p;
            }
            else
                break;
        }
    }

    void down(int i)
    {
        while (true)
        {
            int s = i;
            int l = 2 * i + 1;
            int r = 2 * i + 2;

            if (l < size && smaller(arr[l], arr[s]))
                s = l;

            if (r < size && smaller(arr[r], arr[s]))
                s = r;

            if (s == i)
                break;

            swap(arr[i], arr[s]);
            i = s;
        }
    }

    void push(const char name[], int priority)
    {
        int i = 0;

        while (name[i] != '\0')
        {
            arr[size].name[i] = name[i];
            i++;
        }

        arr[size].name[i] = '\0';
        arr[size].priority = priority;
        arr[size].arrival = count++;

        size++;
        up(size - 1);
    }

    void pop()
    {
        if (size == 0)
            return;

        cout << arr[0].name << endl;

        arr[0] = arr[size - 1];
        size--;

        if (size > 0)
            down(0);
    }

    void peek()
    {
        if (size > 0)
            cout << arr[0].name << endl;
    }
};

int main()
{
    PriorityQueue q;

    q.push("J1", 3);
    q.push("J2", 1);
    q.push("J3", 2);

    q.pop();

    q.push("J4", 1);
    q.push("J5", 3);

    q.pop();
    q.pop();

    q.push("J6", 2);

    q.pop();
    q.pop();
    q.pop();

    return 0;
}