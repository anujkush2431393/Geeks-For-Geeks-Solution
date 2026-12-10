#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    int shortCycle(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        int ans = INT_MAX;

        for (int start = 0; start < V; ++start) {
            vector<int> dist(V, -1);
            vector<int> parent(V, -1);
            queue<int> q;

            dist[start] = 0;
            q.push(start);

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                // Prune if even a single step from u cannot beat current best
                if (dist[u] * 2 + 1 >= ans) {
                    continue;
                }

                for (int v : adj[u]) {
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        parent[v] = u;
                        q.push(v);
                    } else if (parent[u] != v) {
                        // Cycle detected through edge (u, v)
                        ans = min(ans, dist[u] + dist[v] + 1);
                    }
                }
            }
        }

        return (ans == INT_MAX) ? -1 : ans;
    }
};