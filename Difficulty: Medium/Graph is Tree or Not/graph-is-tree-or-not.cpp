#include <vector>
using namespace std;

class Solution {
private:
    bool hasCycleOrDisconnect(int node, int parent, const vector<vector<int>>& adj, vector<bool>& visited) {
        visited[node] = true;

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                if (hasCycleOrDisconnect(neighbor, node, adj, visited)) {
                    return true;
                }
            } else if (neighbor != parent) {
                // Visited neighbor that isn't our parent means a cycle exists
                return true;
            }
        }
        return false;
    }

public:
    bool isTree(int V, vector<vector<int>>& edges) {
        // A tree with V vertices must have exactly V - 1 edges
        if (static_cast<int>(edges.size()) != V - 1) {
            return false;
        }

        vector<vector<int>> adj(V);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            // Self-loop or multiple edges combined with V - 1 count will fail connectivity/cycle checks
            if (u == v) {
                return false;
            }

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<bool> visited(V, false);

        // Check for cycles starting from vertex 0
        if (hasCycleOrDisconnect(0, -1, adj, visited)) {
            return false;
        }

        // Ensure all V vertices are reachable (graph is connected)
        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                return false;
            }
        }

        return true;
    }
};