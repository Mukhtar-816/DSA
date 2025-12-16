#include <iostream>
using namespace std;

/*===========================================================
                    BUBBLE SORT (Concept)
------------------------------------------------------------
→ Bubble Sort is a simple comparison-based sorting algorithm.
→ It repeatedly compares **adjacent elements** and swaps them
  if they are in the wrong order.
→ After each full pass, the **largest element bubbles to the end**.
→ Best Case (already sorted): O(n)
→ Worst Case: O(n²)
→ Stable: Yes
→ In-Place: Yes
===========================================================*/
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {

            // Compare adjacent elements
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }

        // Optimization: Stop if no elements were swapped
        if (!swapped)
            break;
    }
}


/*===========================================================
                    SELECTION SORT (Concept)
------------------------------------------------------------
→ Selection Sort divides array into:
    * Sorted part (left)
    * Unsorted part (right)
→ It repeatedly selects the **minimum element** from the
  unsorted part and places it at the beginning.
→ Best/Worst/Average = O(n²)
→ Stable: No
→ In-Place: Yes
===========================================================*/
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        // Find the minimum element in the remaining array
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }

        // Swap the found minimum with the first unsorted element
        swap(arr[i], arr[minIndex]);
    }
}


/*===========================================================
                    INSERTION SORT (Concept)
------------------------------------------------------------
→ Works like sorting cards in your hand.
→ Builds the sorted array **one element at a time**.
→ Good for **nearly sorted arrays**.
→ How it works:
      - Take the next element (key)
      - Shift larger elements to the right
      - Insert key into correct position
→ Best Case: O(n)
→ Worst Case: O(n²)
→ Stable: Yes
→ In-Place: Yes
===========================================================*/
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        // Shift larger elements to the right
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        // Insert key at correct spot
        arr[j + 1] = key;
    }
}


/*===========================================================
                    COMB SORT (Concept)
------------------------------------------------------------
→ Improvement of Bubble Sort.
→ Bubble Sort is slow because small values ("turtles")
  move slowly to the beginning.

→ Comb Sort fixes this by:
      * Using a **gap** between compared elements
      * Shrink the gap gradually (gap = gap / 1.3)
→ When gap = 1 → It becomes Bubble Sort.

→ Average Time: O(n log n) approx
→ Worst Case: O(n²)
→ In-Place: Yes
→ Faster than Bubble Sort in practice.
===========================================================*/
int getNextGap(int gap) {
    gap = (gap * 10) / 13;   // shrink gap by factor 1.3
    return (gap < 1) ? 1 : gap;
}

void combSort(int arr[], int n) {
    int gap = n;
    bool swapped = true;

    while (gap != 1 || swapped) {

        gap = getNextGap(gap);
        swapped = false;

        // Compare elements at "gap" distance
        for (int i = 0; i + gap < n; i++) {
            if (arr[i] > arr[i + gap]) {
                swap(arr[i], arr[i + gap]);
                swapped = true;
            }
        }
    }
}


/*===========================================================
                    SHELL SORT (Concept)
------------------------------------------------------------
→ Advanced version of Insertion Sort.
→ Regular insertion sort is slow because far-apart elements
  move only one step per iteration.

→ Shell Sort improves this by:
      * Starting with large **gaps**
      * Performing gapped insertion sort
      * Reducing gap each iteration until gap = 1

→ Best Case: O(n log n)
→ Worst Case: ~O(n^(3/2)) depending on gap sequence
→ In-Place: Yes
→ Not Stable
===========================================================*/
void shellSort(int arr[], int n) {
    // Start with largest gap
    for (int gap = n / 2; gap > 0; gap /= 2) {

        // Perform gapped insertion sort
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j = i;

            // Shift elements until correct place found
            while (j >= gap && arr[j - gap] > temp) {
                arr[j] = arr[j - gap];
                j -= gap;
            }

            arr[j] = temp;
        }
    }
}


/*===========================================================
                    UTILITY: PRINT ARRAY
===========================================================*/
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}


/*===========================================================
                        MAIN PROGRAM
------------------------------------------------------------
You can enable any sorting algorithm by uncommenting it.
===========================================================*/
int main() {
    int arr[] = {23, 12, 1, 8, 34, 54, 2, 3};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "Original array: ";
    printArray(arr, n);

    // bubbleSort(arr, n);
    // selectionSort(arr, n);
    // insertionSort(arr, n);
    // combSort(arr, n);
    shellSort(arr, n);  // Currently active

    cout << "Sorted array:   ";
    printArray(arr, n);

    return 0;
}
