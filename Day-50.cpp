#include <vector>

using namespace std;

class Solution {
  public:
    vector<int> decodeArray(vector<int> &presum) {
        int n = static_cast<int>(presum.size());
        if (n == 0) return {};

        vector<int> arr(n);
        arr[0] = presum[0];

        for (int i = 1; i < n; ++i) {
            arr[i] = presum[i] - presum[i - 1];
        }

        return arr;
    }
};