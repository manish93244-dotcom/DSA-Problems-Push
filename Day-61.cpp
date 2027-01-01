#include <algorithm>
#include <vector>

using namespace std;

class Solution {
  public:
    int minDecreasingSub(vector<int>& arr) {
        vector<int> tails;

        for (int x : arr) {
            // Find the first element in tails strictly greater than x
            auto it = upper_bound(tails.begin(), tails.end(), x);

            if (it == tails.end()) {
                tails.push_back(x);
            } else {
                *it = x;
            }
        }

        return static_cast<int>(tails.size());
    }
};
