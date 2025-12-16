#include <iostream>
using namespace std;

class Node
{
public:
    int key;
    Node *next;

    Node(int _key) : key(_key), next(NULL) {};
};

class Stack
{
public:
    Node *top;

    Stack() : top(NULL) {};

    void Push(int key)
    {
        Node *newNode = new Node(key);
        if (!top)
        {
            top = newNode;
            return;
        };

        newNode->next = top;
        top = newNode;
    };

    void Pop()
    {
        if (!top)
        {
            return;
        }

        Node *temp = top;
        top = top->next;
        cout << temp->key << ", ";
        delete temp;
    };
};

class Queue
{
public:
    Node *front;
    Node *rear;

    Queue()
    {
        front = rear = NULL;
    };

    void Enqueue(int key)
    {
        Node *newNode = new Node(key);
        if (!front)
        {
            front = rear = newNode;
            return;
        };

        rear->next = newNode;
        rear= newNode;
    };

    void Dequeue()
    {
        if (!front)
            return;

        Node *temp = front;
        front = front->next;
        cout << temp->key << ", ";
        if (!front)
            rear = NULL;
        delete temp;
    }
};

int main()
{
    Stack S;
    Queue Q;

    S.Push(1);
    S.Push(2);
    S.Push(3);

    S.Pop();
    S.Pop();
    S.Pop();

    Q.Enqueue(1);
    Q.Enqueue(2);
    Q.Enqueue(3);

    Q.Dequeue();
    Q.Dequeue();
    Q.Dequeue();
}