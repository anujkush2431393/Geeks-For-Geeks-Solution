class Solution {
private:
    bool dfs(int node, const vector<vector<int>>& adj, vector<int>& state) {
        state[node] = 1; // Mark node as part of the current recursion path

        for (int neighbor : adj[node]) {
            if (state[neighbor] == 1) {
                // Back-edge to an active ancestor in the current path -> cycle found
                return true;
            }
            if (state[neighbor] == 0) {
                if (dfs(neighbor, adj, state)) {
                    return true;
                }
            }
        }

        state[node] = 2; // Finished exploring all paths from node; no cycle found here
        return false;
    }

public:
    bool isCyclic(vector<vector<int>>& adj) {
        int v = static_cast<int>(adj.size());
        vector<int> state(v, 0);

        // Handle disconnected components
        for (int i = 0; i < v; ++i) {
            if (state[i] == 0) {
                if (dfs(i, adj, state)) {
                    return true;
                }
            }
        }
        return false;
    }
};