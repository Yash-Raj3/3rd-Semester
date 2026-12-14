#include <iostream>
using namespace std;
class CQ
{
public:
    int *arr;
    int cap;
    int rear;
    int front;
    CQ(int c)
    {
        cap = c;
        rear = front = -1;
        arr = new int[cap];
    }
    ~CQ()
    {
        delete[] arr;
    }
    bool isEmpty()
    {
        return (rear == -1 && front == -1);
    }
    bool isFull()
    {
        return (rear + 1) % cap == front;
    }
    void enqueue(int val)
    {
        if (isFull())
        {
            return;
        }
        if (isEmpty())
        {
            front = 0;
            rear = 0;
        }
        else
        {
            rear = (rear + 1) % cap;
        }
        arr[rear] = val;
    }
    void dequeue()
    {
        if (isEmpty())
        {
            return;
        }
        if (rear == front)
        {
            rear = front = -1;
        }
        else
        {
            front = (front + 1) % cap;
        }
    }
    int peek()
    {
        if (isEmpty())
        {
            return -1;
        }
        return arr[front];
    }
    void print()
    {
        int i = front;
        while (true)
        {
            cout << arr[i] << " ";
            if (i == rear)
            {
                break;
            }
            i = (i + 1) % cap;
        }
        cout << endl;
    }
};
int main()
{
    CQ cq(10);
    cq.enqueue(10);
    cq.enqueue(5);
    cq.enqueue(1);
    cq.enqueue(0);
    cq.print();
    cout << cq.peek() << endl;
    cq.dequeue();
    cq.dequeue();
    cq.dequeue();
    cq.print();
}