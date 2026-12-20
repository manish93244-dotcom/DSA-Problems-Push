#include <vector>

using namespace std;

class Solution {
  public:
    void mergeTwoParts(vector<int>& arr) {
        int n = arr.size();
        if (n <= 1) return;
        
        // Find the break point where the sorted order breaks
        int breakIndex = -1;
        for (int i = 0; i < n - 1; i++) {
            if (arr[i] > arr[i+1]) {
                breakIndex = i;
                break;
            }
        }
        
        // If no break point is found, the array is already sorted
        if (breakIndex == -1) return;
        
        // Two sorted parts are arr[0 ... breakIndex] and arr[breakIndex + 1 ... n-1]
        vector<int> temp;
        temp.reserve(n);
        
        int i = 0;
        int j = breakIndex + 1;
        
        // Merge the two sorted parts using two pointers
        while (i <= breakIndex && j < n) {
            if (arr[i] <= arr[j]) {
                temp.push_back(arr[i++]);
            } else {
                temp.push_back(arr[j++]);
            }
        }
        
        // Append remaining elements from the first part, if any
        while (i <= breakIndex) {
            temp.push_back(arr[i++]);
        }
        
        // Append remaining elements from the second part, if any
        while (j < n) {
            temp.push_back(arr[j++]);
        }
        
        // Copy the merged elements back to the original array
        for (int k = 0; k < n; k++) {
            arr[k] = temp[k];
        }
    }
};