#include <vector>

using namespace std;

class Solution {
  public:
    vector<int> rotation(int n) {
        vector<int> bit(n + 1, 0);
        auto add = [&](int idx, int val) {
            for (; idx <= n; idx += idx & -idx) {
                bit[idx] += val;
            }
        };
        auto findKth = [&](int k) {
            int idx = 0;
            int mask = 1;
            while (mask <= n) mask <<= 1;
            mask >>= 1;
            for (; mask > 0; mask >>= 1) {
                int next = idx + mask;
                if (next <= n && bit[next] < k) {
                    idx = next;
                    k -= bit[next];
                }
            }
            return idx + 1; // 1-based index
        };

        // Initially all n positions are empty (1)
        for (int i = 1; i <= n; ++i) {
            add(i, 1);
        }

        vector<int> ans(n);
        int curRank = 1; // 1-based rank among currently remaining empty slots

        for (int k = 1; k <= n; ++k) {
            int rem = n - k + 1;
            // Move k steps forward among the remaining empty slots
            curRank = (curRank - 1 + k) % rem + 1;

            int pos = findKth(curRank);
            ans[pos - 1] = k;
            add(pos, -1); // Mark slot as filled

            // After removing this slot, the next empty slot takes the same rank
            // (wrapping around to 1 if we removed the last remaining slot)
            if (curRank > rem - 1) {
                curRank = 1;
            }
        }

        return ans;
    }
};
