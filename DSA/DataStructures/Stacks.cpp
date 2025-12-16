#include <iostream>
#include <vector>
using namespace std;

// ------------------- Node class (for Linked List stack) -------------------
class Node {
public:
    int key;
    Node *next;

    Node(int _key) : key(_key), next(NULL) {}
};

// ------------------- Stack Class -------------------
class Stack {
public:
    // Linked List stack data
    Node *LinkedListTop;

    // Array stack data
    vector<int> Array;
    int ArrayTop;
    int ArraySize;

    // Constructor
    Stack(int size = 10) : LinkedListTop(NULL), ArrayTop(-1), ArraySize(size) {
        Array.resize(size);
    }

    // ------------------- Linked List Stack Functions -------------------
    void LinkedListPush(int key) {
        Node *newNode = new Node(key);
        newNode->next = LinkedListTop;
        LinkedListTop = newNode;
    }

    void LinkedListPop() {
        if (LinkedListTop == NULL) {
            cout << "Linked List Stack is empty.\n";
            return;
        }
        Node *temp = LinkedListTop;
        LinkedListTop = LinkedListTop->next;
        delete temp;
    }

    void LinkedListPeek() {
        if (LinkedListTop == NULL)
            cout << "Linked List Stack is empty.\n";
        else
            cout << "Linked List Stack Top: " << LinkedListTop->key << endl;
    }

    bool LinkedListIsEmpty() {
        return LinkedListTop == NULL;
    }

    // ------------------- Array Stack Functions -------------------
    void ArrayPush(int key) {
        if (ArrayTop == ArraySize - 1) {
            cout << "Array Stack Overflow!\n";
            return;
        }
        Array[++ArrayTop] = key;
    }

    void ArrayPop() {
        if (ArrayTop == -1) {
            cout << "Array Stack is empty.\n";
            return;
        }
        ArrayTop--;
    }

    void ArrayPeek() {
        if (ArrayTop == -1)
            cout << "Array Stack is empty.\n";
        else
            cout << "Array Stack Top: " << Array[ArrayTop] << endl;
    }

    bool ArrayIsEmpty() {
        return ArrayTop == -1;
    }

    // Display both stacks
    void DisplayStacks() {
        cout << "\n--- Current Stacks ---\n";

        // Linked List stack
        cout << "Linked List Stack (Top to Bottom): ";
        Node *curr = LinkedListTop;
        while (curr) {
            cout << curr->key << " ";
            curr = curr->next;
        }
        cout << endl;

        // Array stack
        cout << "Array Stack (Bottom to Top): ";
        for (int i = 0; i <= ArrayTop; i++) {
            cout << Array[i] << " ";
        }
        cout << endl;
    }
};

// ------------------- Main Function -------------------
int main() {
    Stack stack(5);

    // Using Linked List Stack
    stack.LinkedListPush(10);
    stack.LinkedListPush(20);
    stack.LinkedListPush(30);

    stack.LinkedListPeek(); // should print 30

    // Using Array Stack
    stack.ArrayPush(100);
    stack.ArrayPush(200);
    stack.ArrayPush(300);

    stack.ArrayPeek(); // should print 300

    // Display both stacks
    stack.DisplayStacks();

    // Pop one from each
    stack.LinkedListPop();
    stack.ArrayPop();

    cout << "\nAfter popping one element each:\n";
    stack.DisplayStacks();
}
