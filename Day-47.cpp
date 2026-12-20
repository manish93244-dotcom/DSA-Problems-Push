#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class Solution {
  public:
    int minTime(vector<int> &duration, vector<vector<int>> &dependencies) {
        int n = duration.size();
        vector<vector<int>> adj(n);
        vector<int> inDegree(n, 0);

        // Build adjacency list and compute in-degrees
        for (const auto &dep : dependencies) {
            int u = dep[0];
            int v = dep[1];
            adj[u].push_back(v);
            inDegree[v]++;
        }

        queue<int> q;
        vector<int> completionTime(n, 0);

        // Enqueue nodes with zero in-degree (no dependencies)
        for (int i = 0; i < n; ++i) {
            if (inDegree[i] == 0) {
                q.push(i);
                completionTime[i] = duration[i];
            }
        }

        int processedNodes = 0;
        int maxTotalTime = 0;

        // Topological Sort using Kahn's Algorithm
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            processedNodes++;

            maxTotalTime = max(maxTotalTime, completionTime[u]);

            for (int v : adj[u]) {
                // Earliest time to finish v is max time of all predecessor completion times + duration[v]
                completionTime[v] = max(completionTime[v], completionTime[u] + duration[v]);

                inDegree[v]--;
                if (inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        // If not all nodes are processed, a cycle exists
        if (processedNodes != n) {
            return -1;
        }

        return maxTotalTime;
    }
};