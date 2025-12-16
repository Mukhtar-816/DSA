#include <iostream>
using namespace std;

//Bubble Sort
void BubbleSort(int arr[], int n) {
    for(int i = 0; i < n - 1;i++) {
                    bool swaped = false;

        for (int j = 0; j < n - i -1; j++) {
            if (arr[j] > arr[j+1] ){
                swap(arr[j], arr[j+1]);
                swaped = true;
            }
        }

        if (!swaped) return;
    }
};


//Selection sort
void SelectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i +1; j< n; j++){
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        swap(arr[minIndex], arr[i]);
    }
};


//insertion Sort 
void InsertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 &&  arr[j]> key) {
            arr[j+1]= arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
};

//ShellSort
void ShellSort (int arr[], int n) {
    for (int gap = n/2; gap > 0; gap/=2){
        for (int i = gap; i < n; i++) {
            int key = arr[i];
            int j = i - gap;

            while (j >= 0 && arr[j] > key) {
                arr[j + gap] = arr[j];
                j -=gap;
            }

            arr[j + gap] = key;
        }
    }
};


//Merge Sort

void Merge (int arr[], int l, int m, int h){
    int LL = m - l + 1;
    int RL = h -m;

    int LS[LL], RS[RL];

    for (int i = 0; i < LL; i++) LS[i] = arr[l + i];
    for (int i = 0; i < RL; i++) RS[i] = arr[m + 1 + i];

    int i = 0, j = 0, k = l;

    while (i < LL && j < RL) {
        if (LS[i] < RS[j]) arr[k++] = LS[i++];
        else arr[k++] = RS[j++];
    }

    while (i< LL) {
        arr[k++] = LS[i++];
    };

    while (j < RL) {
        arr[k++] = RS[j++];
    };
};

void MergeSort(int arr[], int l, int h) {
    if ( l < h) {
        int m = l + (h - l)/2;
        MergeSort(arr, l, m);
        MergeSort(arr, m+1, h);
        Merge(arr, l, m, h);
    }
};


//QuickSort 

int Partition (int arr[], int l, int h) {
    int pivot = arr[h];
    int i = l - 1;

    for (int j = l; j < h; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    };

    swap(arr[i + 1], arr[h]);
    return i+1;
}
void QuickSort(int arr[], int l, int h){
    if (l < h) {
        int p = Partition(arr, l, h);
        QuickSort(arr, l, p - 1);
        QuickSort(arr, p+1, h);
    }
}




int main () {
    int n = 6;
    int arr[n] = {1, 8, 2, 7, 3, 6};

    // BubbleSort(arr, n);
    // SelectionSort(arr, n);
    // InsertionSort(arr, n);
    // ShellSort(arr, n);
    // MergeSort(arr, 0, n -1);
    QuickSort(arr, 0, n-1);

    for (int value : arr) {
        cout << value << ", ";
    }
};