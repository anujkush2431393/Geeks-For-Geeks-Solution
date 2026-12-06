#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    void dfs(int curr, int target, const vector<vector<int>>& revAdj,
             vector<bool>& visited, vector<int>& ancestors) {
        visited[curr] = true;
        for (int prev : revAdj[curr]) {
            if (!visited[prev]) {
                ancestors.push_back(prev);
                dfs(prev, target, revAdj, visited, ancestors);
            }
        }
    }

    vector<vector<int>> findAncestors(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        vector<vector<int>> revAdj(V);

        // Reverse edges: if u -> v exists in adj, add u to revAdj[v]
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                revAdj[v].push_back(u);
            }
        }

        vector<vector<int>> result(V);
        for (int v = 0; v < V; ++v) {
            vector<bool> visited(V, false);
            vector<int> ancestors;
            dfs(v, v, revAdj, visited, ancestors);
            sort(ancestors.begin(), ancestors.end());
            result[v] = move(ancestors);
        }

        return result;
    }
};