#include <iostream>
using namespace std;

class PriorityQueue {
private:
    int arr[100];  // Array to store heap elements
    int size;      // Current number of elements

    //-------------------------
    // Heapify Up (for insertion)
    //-------------------------
    void HeapifyUp(int index) {
        if (index == 0) return; // root reached
        int parent = (index - 1) / 2;

        if (arr[index] > arr[parent]) {
            swap(arr[index], arr[parent]);
            HeapifyUp(parent); // recursive
        }
    }

    //-------------------------
    // Heapify Down (for extraction)
    //-------------------------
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
            HeapifyDown(largest); // recursive
        }
    }

public:
    //-------------------------
    // Constructor
    //-------------------------
    PriorityQueue() {
        size = 0;
    }

    //-------------------------
    // Insert element (enqueue)
    //-------------------------
    void Enqueue(int val) {
        arr[size] = val;
        HeapifyUp(size);
        size++;
    }

    //-------------------------
    // Extract maximum element (dequeue)
    //-------------------------
    int ExtractMax() {
        if (size == 0) {
            cout << "Priority Queue is empty!" << endl;
            return -1; // or throw error
        }
        int maxVal = arr[0];          // root is maximum
        arr[0] = arr[size - 1];       // move last element to root
        size--;
        HeapifyDown(0);               // restore heap
        return maxVal;
    }

    //-------------------------
    // Peek maximum element
    //-------------------------
    int Peek() {
        if (size == 0) {
            cout << "Priority Queue is empty!" << endl;
            return -1;
        }
        return arr[0];
    }

    //-------------------------
    // Display queue
    //-------------------------
    void ShowQueue() {
        for (int i = 0; i < size; i++)
            cout << arr[i] << ", ";
        cout << endl;
    }
};

//-------------------------
// Test Priority Queue
//-------------------------
int main() {
    PriorityQueue pq;

    pq.Enqueue(10);
    pq.Enqueue(5);
    pq.Enqueue(20);
    pq.Enqueue(15);

    cout << "Priority Queue after insertions: ";
    pq.ShowQueue();

    cout << "Max element: " << pq.Peek() << endl;

    cout << "Extracting max: " << pq.ExtractMax() << endl;
    cout << "Priority Queue after extracting max: ";
    pq.ShowQueue();

    cout << "Extracting max: " << pq.ExtractMax() << endl;
    cout << "Priority Queue after extracting max: ";
    pq.ShowQueue();

    return 0;
}
