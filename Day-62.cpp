#include <vector>

using namespace std;

class Solution {
  private:
    long long countAtMost(const vector<int>& arr, int bound) {
        long long total = 0;
        long long len = 0;

        for (int x : arr) {
            if (x <= bound) {
                ++len;
                total += len;
            } else {
                len = 0;
            }
        }

        return total;
    }

  public:
    int countSubarrays(vector<int>& arr, int l, int r) {
        return static_cast<int>(countAtMost(arr, r) - countAtMost(arr, l - 1));
    }
};
