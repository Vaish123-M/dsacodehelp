#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    // Function to find peak index in a mountain array
    int find_pivot(vector<int> v) {
        int s = 0, e = v.size() - 1;
        int mid = (s + e) / 2;
        while (s < e) {
            if (v[mid] < v[mid + 1])
                s = mid + 1;
            else
                e = mid;
            mid = (s + e) / 2;
        }
        return s;
    }

    int peakIndexInMountainArray(vector<int>& arr) {
        return find_pivot(arr);
    }
};

int main() {
    int n;
    cout << "Enter number of elements in the mountain array: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter mountain array elements (strictly increasing then decreasing):\n";
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

    Solution sol;
    int peakIndex = sol.peakIndexInMountainArray(arr);

    cout << "Peak index in the mountain array is: " << peakIndex << endl;
    cout << "Peak element is: " << arr[peakIndex] << endl;

    return 0;
}
