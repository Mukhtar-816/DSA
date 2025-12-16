#include <iostream>
using namespace std;

class Heap {
private:
    int arr[100];  // Array to store heap elements
    int size;      // Current number of elements in heap

    //-------------------------
    // Heapify Up (for Insert)
    //-------------------------
    /*
        Conceptual Flow:
        1. Insert element at last index.
        2. Compare child with parent:
            - If child > parent → swap
            - Move to parent index
        3. Repeat recursively until root reached or parent >= child
    */
    void HeapifyUp(int index) {
        if (index == 0) return; // Root reached
        int parent = (index - 1) / 2;

        if (arr[index] > arr[parent]) {
            swap(arr[index], arr[parent]);
            HeapifyUp(parent); // recursive call
        }
    }

    //-------------------------
    // Heapify Down (for Delete)
    //-------------------------
    /*
        Conceptual Flow:
        1. Replace root with last element after deletion.
        2. Compare parent with its children:
            - Find largest among parent, left, right
            - If parent < largest child → swap
            - Move to largest child index
        3. Repeat recursively until leaf or parent >= children
    */
    void HeapifyDown(int index) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && arr[left] > arr[largest])
            largest = left;

        if (right < size && arr[right] > arr[largest])
            largest = right;

        if (largest != index) {
            swap(arr[index], arr[largest]);
            HeapifyDown(largest); // recursive call
        }
    }

public:
    //-------------------------
    // Constructor
    //-------------------------
    Heap() {
        size = 0;
    }

    //-------------------------
    // Insert element
    //-------------------------
    /*
        Flow:
        1. Add element at last index.
        2. Call HeapifyUp(lastIndex) to restore max-heap property.
    */
    void Insert(int val) {
        arr[size] = val;
        HeapifyUp(size);
        size++;
    }

    //-------------------------
    // Delete root (maximum element)
    //-------------------------
    /*
        Flow:
        1. Swap root with last element.
        2. Reduce heap size by 1.
        3. Call HeapifyDown(0) to restore heap property.
    */
    void Delete() {
        if (size == 0) return;
        swap(arr[0], arr[size - 1]);
        size--;
        HeapifyDown(0);
    }

    //-------------------------
    // Display heap
    //-------------------------
    void ShowHeap() {
        for (int i = 0; i < size; i++)
            cout << arr[i] << ", ";
        cout << endl;
    }
};

//-------------------------
// Standalone Heapify for array (BuildHeap / HeapSort)
//-------------------------
/*
    Flow:
    1. Check parent and children of index.
    2. Find largest among them.
    3. Swap parent with largest child if needed.
    4. Recursively call HeapifyArray on swapped child.
*/
void HeapifyArray(int arr[], int n, int index) {
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != index) {
        swap(arr[index], arr[largest]);
        HeapifyArray(arr, n, largest); // recursive call
    }
}

//-------------------------
// Standalone BuildHeap
//-------------------------
/*
    Flow:
    1. Start from last parent node: n/2 - 1 down to 0.
    2. Call HeapifyArray on each index.
    3. After all calls, array satisfies max-heap property.
*/
void BuildHeapArray(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        HeapifyArray(arr, n, i);
}

//-------------------------
// Standalone HeapSort
//-------------------------
/*
    Flow:
    1. Build max heap from array.
    2. Swap root (max) with last element.
    3. Reduce heap size by 1.
    4. Call HeapifyArray on root to fix heap.
    5. Repeat until heap size = 1.
    6. Result: array sorted in ascending order.
*/
void HeapSortArray(int arr[], int n) {
    // Step 1: Build heap
    BuildHeapArray(arr, n);

    // Step 2: Extract max one by one
    for (int i = n - 1; i >= 1; i--) {
        swap(arr[0], arr[i]);       // move max to end
        HeapifyArray(arr, i, 0);    // fix reduced heap
    }
}

int main() {
    //---------------- Heap Class Test ----------------
    cout << "--- Heap Class Operations ---" << endl;
    Heap heap;

    heap.Insert(5);
    heap.Insert(10);
    heap.Insert(15);
    heap.Insert(100);
    heap.Insert(3);

    cout << "Heap after insertions: ";
    heap.ShowHeap();

    heap.Delete();
    cout << "Heap after deleting root: ";
    heap.ShowHeap();

    //---------------- Standalone BuildHeap ----------------
    cout << "\n--- Standalone BuildHeap ---" << endl;
    int arr1[6] = {2, 3, 4, 80, 5, 1};
    BuildHeapArray(arr1, 6);

    cout << "Array after BuildHeap: ";
    for (int i = 0; i < 6; i++)
        cout << arr1[i] << ", ";
    cout << endl;

    //---------------- Standalone HeapSort ----------------
    cout << "\n--- Standalone HeapSort ---" << endl;
    int arr2[6] = {2, 3, 4, 80, 5, 1};
    HeapSortArray(arr2, 6);

    cout << "Array after HeapSort: ";
    for (int i = 0; i < 6; i++)
        cout << arr2[i] << ", ";
    cout << endl;

    return 0;
}
