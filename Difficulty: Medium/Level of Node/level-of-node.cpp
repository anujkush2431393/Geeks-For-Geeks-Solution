#include <vector>
#include <queue>

using namespace std;

class Solution {
  public:
    int nodeLevel(vector<vector<int>>& adj, int x) {
        int V = adj.size();
        if (x < 0 || x >= V) return -1;
        if (x == 0) return 0;

        vector<bool> visited(V, false);
        queue<pair<int, int>> q; // {vertex, current_level}

        visited[0] = true;
        q.push({0, 0});

        while (!q.empty()) {
            auto [curr, level] = q.front();
            q.pop();

            for (int neighbor : adj[curr]) {
                if (neighbor == x) {
                    return level + 1;
                }
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push({neighbor, level + 1});
                }
            }
        }

        return -1; // x is not reachable from vertex 0
    }
};