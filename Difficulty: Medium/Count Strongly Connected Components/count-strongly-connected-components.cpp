class Solution {
private:
    void dfsOrder(int node, const vector<vector<int>>& adj, vector<bool>& visited, stack<int>& order) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfsOrder(neighbor, adj, visited, order);
            }
        }
        order.push(node);
    }

    void dfsReverse(int node, const vector<vector<int>>& revAdj, vector<bool>& visited) {
        visited[node] = true;
        for (int neighbor : revAdj[node]) {
            if (!visited[neighbor]) {
                dfsReverse(neighbor, revAdj, visited);
            }
        }
    }

public:
    int countSCC(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        vector<bool> visited(V, false);
        stack<int> order;

        // 1. Order vertices by finish time in a standard DFS
        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                dfsOrder(i, adj, visited, order);
            }
        }

        // 2. Build the transposed (reversed) graph
        vector<vector<int>> revAdj(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                revAdj[v].push_back(u);
            }
        }

        // 3. Pop in finish-time order and DFS on the reversed graph
        fill(visited.begin(), visited.end(), false);
        int sccCount = 0;

        while (!order.empty()) {
            int node = order.top();
            order.pop();
            if (!visited[node]) {
                ++sccCount;
                dfsReverse(node, revAdj, visited);
            }
        }

        return sccCount;
    }
};