#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int n = adj.size();
        if (n == 1) return {0};

        vector<int> degree(n, 0);
        queue<int> q;

        for (int i = 0; i < n; ++i) {
            degree[i] = adj[i].size();
            if (degree[i] == 1) {
                q.push(i);
            }
        }

        int remaining = n;
        while (remaining > 2) {
            int leafCount = q.size();
            remaining -= leafCount;

            for (int i = 0; i < leafCount; ++i) {
                int leaf = q.front();
                q.pop();

                for (int neighbor : adj[leaf]) {
                    degree[neighbor]--;
                    if (degree[neighbor] == 1) {
                        q.push(neighbor);
                    }
                }
            }
        }

        vector<int> ans;
        while (!q.empty()) {
            ans.push_back(q.front());
            q.pop();
        }
        return ans;
    }
};