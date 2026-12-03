#include <vector>
using namespace std;

class Solution {
private:
    bool isSafe(int node, const vector<vector<int>>& adj, const vector<int>& color, int c) {
        for (int neighbor : adj[node]) {
            if (color[neighbor] == c) {
                return false;
            }
        }
        return true;
    }

    bool backtrack(int node, int V, const vector<vector<int>>& adj, vector<int>& color, int m) {
        // Base case: all vertices from 0 to V - 1 have been validly colored
        if (node == V) {
            return true;
        }

        // Try assigning each color from 1 to m
        for (int c = 1; c <= m; ++c) {
            if (isSafe(node, adj, color, c)) {
                color[node] = c;
                if (backtrack(node + 1, V, adj, color, m)) {
                    return true;
                }
                // Backtrack if this color choice doesn't lead to a valid full coloring
                color[node] = 0;
            }
        }

        return false;
    }

public:
    bool graphColoring(vector<vector<int>>& adj, int m) {
        int V = static_cast<int>(adj.size());
        vector<int> color(V, 0);
        return backtrack(0, V, adj, color, m);
    }
};