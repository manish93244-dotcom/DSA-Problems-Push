#include <algorithm>
#include <deque>
#include <vector>

using namespace std;

class Solution {
  public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = static_cast<int>(arr.size());
        if (n == 0) return 0;

        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + arr[i];
        }

        deque<int> maxDeque; // Stores indices in decreasing order of arr[idx]
        long long limit = k;
        int left = 0;
        int best = 0;

        for (int right = 0; right < n; ++right) {
            while (!maxDeque.empty() && arr[maxDeque.back()] <= arr[right]) {
                maxDeque.pop_back();
            }
            maxDeque.push_back(right);

            while (left <= right) {
                long long maxVal = arr[maxDeque.front()];
                long long len = right - left + 1;
                long long sum = pref[right + 1] - pref[left];
                long long cost = len * maxVal - sum;

                if (cost <= limit) break;

                ++left;
                while (!maxDeque.empty() && maxDeque.front() < left) {
                    maxDeque.pop_front();
                }
            }

            best = max(best, right - left + 1);
        }

        return best;
    }
};