#include <algorithm>
#include <vector>

using namespace std;

class Solution {
  public:
    int minTime(vector<int>& times) {
        int n = static_cast<int>(times.size());
        if (n == 0) return 0;
        if (n == 1) return times[0];

        sort(times.begin(), times.end());
        if (n == 2) return times[1];
        if (n == 3) return times[0] + times[1] + times[2];

        long long total = 0;
        int rem = n;

        while (rem > 3) {
            long long opt1 = static_cast<long long>(times[rem - 1]) + times[rem - 2] + 2LL * times[0];
            long long opt2 = static_cast<long long>(times[rem - 1]) + 2LL * times[1] + times[0];
            total += min(opt1, opt2);
            rem -= 2;
        }

        if (rem == 3) {
            total += static_cast<long long>(times[0]) + times[1] + times[2];
        } else if (rem == 2) {
            total += times[1];
        }

        return static_cast<int>(total);
    }
};
