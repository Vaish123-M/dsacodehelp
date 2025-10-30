#include <iostream>
#include <vector>
using namespace std;

// Function to find first occurrence of key
int firstOcc(vector<int>& arr, int n, int key) {
    int s = 0, e = n - 1;
    int ans = -1;
    while (s <= e) {
        int mid = s + (e - s) / 2;
        if (arr[mid] == key) {
            ans = mid;
            e = mid - 1;
        } else if (key > arr[mid]) {
            s = mid + 1;
        } else {
            e = mid - 1;
        }
    }
    return ans;
}

// Function to find last occurrence of key
int lastOcc(vector<int>& arr, int n, int key) {
    int s = 0, e = n - 1;
    int ans = -1;
    while (s <= e) {
        int mid = s + (e - s) / 2;
        if (arr[mid] == key) {
            ans = mid;
            s = mid + 1;
        } else if (key > arr[mid]) {
            s = mid + 1;
        } else {
            e = mid - 1;
        }
    }
    return ans;
}

// Function to return first and last positions
pair<int, int> firstAndLastPosition(vector<int>& arr, int n, int key) {
    pair<int, int> p;
    p.first = firstOcc(arr, n, key);
    p.second = lastOcc(arr, n, key);
    return p;
}

int main() {
    vector<int> arr = {1, 2, 3, 3, 3, 4, 5};
    int key = 3;
    int n = arr.size();

    pair<int, int> result = firstAndLastPosition(arr, n, key);

    if (result.first != -1) {
        cout << "First Occurrence of " << key << " is at index: " << result.first << endl;
        cout << "Last Occurrence of " << key << " is at index: " << result.second << endl;
    } else {
        cout << "Element " << key << " not found in the array." << endl;
    }

    return 0;
}
