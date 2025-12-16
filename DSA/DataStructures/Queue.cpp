#include <iostream>
#include <vector>
using namespace std;

// ---------------- Node Class ----------------
class Node {
public:
    int key;
    Node *next;

    Node(int _key) : key(_key), next(NULL) {}
};

// ---------------- Queue Class ----------------
class Queue {
public:
    // Linked List Queue pointers
    Node *front;
    Node *rear;

    // Array Queue variables
    vector<int> arr;
    int frontIndex;
    int rearIndex;
    int maxSize;

    // Constructor
    Queue(int size = 10) : front(NULL), rear(NULL), frontIndex(-1), rearIndex(-1), maxSize(size) {
        arr.resize(size);
    }

    // ---------------- Linked List Queue Functions ----------------
    void LinkedListEnqueue(int key) {
        Node *newNode = new Node(key);
        if (!rear) { // empty queue
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }

    void LinkedListDequeue() {
        if (!front) {
            cout << "Linked List Queue is empty.\n";
            return;
        }
        Node *temp = front;
        front = front->next;
        if (!front) rear = NULL; // if queue becomes empty
        delete temp;
    }

    void LinkedListDisplay() {
        Node *temp = front;
        cout << "Linked List Queue (Front -> Rear): ";
        while (temp) {
            cout << temp->key << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // ---------------- Array Queue Functions ----------------
    void ArrayEnqueue(int key) {
        if (rearIndex == maxSize - 1) {
            cout << "Array Queue Overflow!\n";
            return;
        }
        if (frontIndex == -1) frontIndex = 0;
        arr[++rearIndex] = key;
    }

    void ArrayDequeue() {
        if (frontIndex == -1 || frontIndex > rearIndex) {
            cout << "Array Queue is empty.\n";
            frontIndex = rearIndex = -1;
            return;
        }
        frontIndex++;
    }

    void ArrayDisplay() {
        if (frontIndex == -1 || frontIndex > rearIndex) {
            cout << "Array Queue is empty.\n";
            return;
        }
        cout << "Array Queue (Front -> Rear): ";
        for (int i = frontIndex; i <= rearIndex; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

// ---------------- Main Function ----------------
int main() {
    Queue q(5);

    // Linked List Queue
    q.LinkedListEnqueue(10);
    q.LinkedListEnqueue(20);
    q.LinkedListEnqueue(30);
    q.LinkedListDisplay();

    q.LinkedListDequeue();
    q.LinkedListDisplay();

    // Array Queue
    q.ArrayEnqueue(100);
    q.ArrayEnqueue(200);
    q.ArrayEnqueue(300);
    q.ArrayDisplay();

    q.ArrayDequeue();
    q.ArrayDisplay();

    return 0;
}
