#include <vector>
#include <queue>
#include <utility>

using namespace std;

class Solution {
public:
    int primMST(vector<vector<vector<int>>>& adj) {
        int V = adj.size();
        vector<bool> visited(V, false);

        // Min-heap storing {edge_weight, vertex}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        // Start from vertex 0 with weight 0
        pq.push({0, 0});
        int mstWeight = 0;

        while (!pq.empty()) {
            auto [wt, u] = pq.top();
            pq.pop();

            if (visited[u]) {
                continue;
            }

            // Include vertex u in the MST
            visited[u] = true;
            mstWeight += wt;

            // Explore neighbors of u
            for (const auto& edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];
                if (!visited[v]) {
                    pq.push({w, v});
                }
            }
        }

        return mstWeight;
    }
};