#include <iostream>
using namespace std;


//Linear Search 
int LinearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            return i;
        } 
    }
    return -1;
};


//Binary Search 
int BinarySearch(int arr[], int n, int key) {
    int l = 0, h = n - 1;
    while (l <= h) {
        int mid = l + (h-l)/2;

        if (arr[mid] == key) return mid;
        else if (key > arr[mid]) l = mid + 1;
        else h = mid - 1;
    }

    return -1;
}


int main () {
    int n = 6;
    int arr[n] = {1, 2, 3, 4, 5, 6};


    // int ans = LinearSearch(arr, n, 3);
    int ans = BinarySearch(arr, n , 3);

    cout << ans << endl;
};