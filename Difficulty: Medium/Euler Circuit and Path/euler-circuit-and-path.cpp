class Solution {
private:
    void dfs(int node, const vector<vector<int>>& adj, vector<bool>& visited) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, adj, visited);
            }
        }
    }

    bool isConnectedNonZeroDegree(int n, const vector<vector<int>>& adj) {
        int start = -1;
        for (int i = 0; i < n; ++i) {
            if (!adj[i].empty()) {
                start = i;
                break;
            }
        }

        // If there are no edges in the graph at all, it trivially has a Euler circuit
        if (start == -1) {
            return true;
        }

        vector<bool> visited(n, false);
        dfs(start, adj, visited);

        // Ensure every vertex with at least one edge was reached
        for (int i = 0; i < n; ++i) {
            if (!adj[i].empty() && !visited[i]) {
                return false;
            }
        }

        return true;
    }

public:
    int isEulerCircuit(vector<vector<int>>& adj) {
        int n = static_cast<int>(adj.size());

        if (!isConnectedNonZeroDegree(n, adj)) {
            return 0;
        }

        int oddDegreeCount = 0;
        for (int i = 0; i < n; ++i) {
            if (adj[i].size() % 2 != 0) {
                ++oddDegreeCount;
            }
        }

        if (oddDegreeCount == 0) {
            return 2; // Eulerian Circuit
        }
        if (oddDegreeCount == 2) {
            return 1; // Eulerian Path
        }
        return 0;
    }
};