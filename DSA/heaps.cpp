#include <iostream>
using namespace std;

class Heap
{
public:
    int arr[100];
    int size = 0;

    Heap() {};


    void HeapifyUp(int i) {
        if (i > 0) {
            int parent = (i - 1) / 2;
            if (arr[parent] < arr[i]){
                swap(arr[parent], arr[i]);
                HeapifyUp(parent);
            }
        }
    };


    void HeapifyDown(int i) {
        if (i == size - 1) return;

        int largest = i;
        int leftChild = 2 * i + 1;
        int rightChild = 2 * i + 2;

        if (leftChild < size && arr[leftChild] > arr[largest]){
            largest = leftChild;
        }
        if (rightChild < size && arr[rightChild] > arr[largest]){
            largest = rightChild;
        }

        if (largest != i) {
            swap(arr[largest], arr[i]);
            HeapifyDown(largest);
        }
    }

    void Insert(int key)
    {
        arr[size] = key;

        HeapifyUp(size);

        size++;
    };


    void Delete () {
        if (size == 0) return;
        swap(arr[size-1], arr[0]);
        size--;
        HeapifyDown(0);
    };
}