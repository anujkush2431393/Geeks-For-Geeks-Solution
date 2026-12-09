#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        int n = adj.size();
        const int INF = 1e9;
        int minCycle = INF;

        // Helper: shortest path from src to dest ignoring the direct edge (src <-> dest) with weight edgeW
        auto dijkstra = [&](int src, int dest, int edgeW) -> int {
            vector<int> dist(n, INF);
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

            dist[src] = 0;
            pq.push({0, src});

            bool skippedEdge = false;

            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();

                if (d > dist[u]) continue;
                if (u == dest) break;

                for (const auto& edge : adj[u]) {
                    int v = edge[0];
                    int w = edge[1];

                    // Skip only one instance of the direct edge (src <-> dest) with weight edgeW
                    if (!skippedEdge && ((u == src && v == dest && w == edgeW) ||
                                         (u == dest && v == src && w == edgeW))) {
                        skippedEdge = true;
                        continue;
                    }

                    if (dist[u] != INF && dist[u] + w < dist[v]) {
                        dist[v] = dist[u] + w;
                        pq.push({dist[v], v});
                    }
                }
            }

            return dist[dest];
        };

        for (int u = 0; u < n; ++u) {
            for (const auto& edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];

                // Avoid processing the same undirected pair twice when u > v
                if (u < v) {
                    int shortestPath = dijkstra(u, v, w);
                    if (shortestPath < INF) {
                        minCycle = min(minCycle, shortestPath + w);
                    }
                }
            }
        }

        return (minCycle == INF) ? -1 : minCycle;
    }
};