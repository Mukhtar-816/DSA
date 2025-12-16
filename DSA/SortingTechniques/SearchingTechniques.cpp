#include <iostream>
using namespace std;

/*───────────────────────────────────────────────
    LINEAR SEARCH (ARRAY)
    Works on any array (sorted OR unsorted)
────────────────────────────────────────────────*/
int linearSearchArray(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key)
            return i;  // return the index
    }
    return -1; // not found
}


/*───────────────────────────────────────────────
    BINARY SEARCH (ARRAY)
    Requires: Sorted array
────────────────────────────────────────────────*/
int binarySearch(int arr[], int n, int key) {
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid] == key)
            return mid;

        else if (key < arr[mid])
            right = mid - 1;

        else
            left = mid + 1;
    }
    return -1; // not found
}


/*───────────────────────────────────────────────
    INTERPOLATION SEARCH (ARRAY)
    Best for Uniformly Distributed Sorted Data
────────────────────────────────────────────────*/
int interpolationSearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;

    while (low <= high && key >= arr[low] && key <= arr[high]) {

        // Estimate position using interpolation formula
        int pos = low + ((key - arr[low]) * (high - low) /
                        (arr[high] - arr[low]));

        if (arr[pos] == key)
            return pos;

        if (arr[pos] < key)
            low = pos + 1;
        else
            high = pos - 1;
    }
    return -1; // not found
}


/*───────────────────────────────────────────────
    LINKED LIST STRUCTURE + LINEAR SEARCH
────────────────────────────────────────────────*/

struct Node {
    int data;
    Node* next;
};

// Insert at end
void insert(Node*& head, int value) {
    Node* newNode = new Node{value, nullptr};

    if (head == nullptr) {
        head = newNode;
        return;
    }

    Node* temp = head;
    while (temp->next != nullptr)
        temp = temp->next;

    temp->next = newNode;
}

// Linear search in Linked List
int linearSearchList(Node* head, int key) {
    int index = 0;
    while (head != nullptr) {
        if (head->data == key)
            return index;
        head = head->next;
        index++;
    }
    return -1; // not found
}


/*───────────────────────────────────────────────
                MAIN FUNCTION (TEST)
────────────────────────────────────────────────*/
int main() {
    // ARRAY EXAMPLE
    int arr[] = {10, 20, 30, 40, 50, 60};
    int n = sizeof(arr) / sizeof(arr[0]);
    int key = 40;

    cout << "Linear Search (Array): ";
    cout << linearSearchArray(arr, n, key) << endl;

    cout << "Binary Search: ";
    cout << binarySearch(arr, n, key) << endl;

    cout << "Interpolation Search: ";
    cout << interpolationSearch(arr, n, key) << endl;


    // LINKED LIST EXAMPLE
    Node* head = nullptr;
    insert(head, 10);
    insert(head, 20);
    insert(head, 30);
    insert(head, 40);
    insert(head, 50);

    cout << "Linear Search (Linked List): ";
    cout << linearSearchList(head, key) << endl;

    return 0;
}
