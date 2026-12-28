#include <vector>

using namespace std;

class Solution {
  public:
    int subarrayRanges(vector<int>& arr) {
        int n = static_cast<int>(arr.size());
        if (n == 0) return 0;

        vector<int> leftMin(n), rightMin(n), leftMax(n), rightMax(n);
        vector<int> st;

        // Previous strictly smaller element
        st.clear();
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && arr[st.back()] > arr[i]) {
                st.pop_back();
            }
            leftMin[i] = st.empty() ? (i + 1) : (i - st.back());
            st.push_back(i);
        }

        // Next smaller-or-equal element
        st.clear();
        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && arr[st.back()] >= arr[i]) {
                st.pop_back();
            }
            rightMin[i] = st.empty() ? (n - i) : (st.back() - i);
            st.push_back(i);
        }

        // Previous strictly greater element
        st.clear();
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && arr[st.back()] < arr[i]) {
                st.pop_back();
            }
            leftMax[i] = st.empty() ? (i + 1) : (i - st.back());
            st.push_back(i);
        }

        // Next greater-or-equal element
        st.clear();
        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && arr[st.back()] <= arr[i]) {
                st.pop_back();
            }
            rightMax[i] = st.empty() ? (n - i) : (st.back() - i);
            st.push_back(i);
        }

        long long total = 0;
        for (int i = 0; i < n; ++i) {
            long long maxCount = 1LL * leftMax[i] * rightMax[i];
            long long minCount = 1LL * leftMin[i] * rightMin[i];
            total += static_cast<long long>(arr[i]) * (maxCount - minCount);
        }

        return static_cast<int>(total);
    }
};
