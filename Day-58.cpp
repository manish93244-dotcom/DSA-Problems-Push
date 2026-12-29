#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
  public:
    int minSubsets(vector<int>& arr) {
        unordered_map<int, int> freq;
        int maxFreq = 0;

        for (int x : arr) {
            maxFreq = max(maxFreq, ++freq[x]);
        }

        return maxFreq;
    }
};
