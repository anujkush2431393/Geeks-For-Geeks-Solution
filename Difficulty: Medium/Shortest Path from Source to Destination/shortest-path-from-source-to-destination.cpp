#include <vector>
#include <queue>
#include <limits>

using namespace std;

class Solution {
public:
    vector<int> shortestPath(vector<vector<vector<int>>>& adj, int src, int dest) {
        int n = static_cast<int>(adj.size());
        const long long INF = numeric_limits<long long>::max();

        vector<long long> dist(n + 1, INF);

        // Min-heap of (distance, vertex)
        using State = pair<long long, int>;
        priority_queue<State, vector<State>, greater<State>> pq;

        // 1. Run Dijkstra backwards from dest
        dist[dest] = 0;
        pq.push({0, dest});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u]) continue;

            for (const auto& edge : adj[u - 1]) {
                int v = edge[0];
                long long w = edge[1];

                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[src] == INF) {
            return {-1};
        }

        // 2. Reconstruct the lexicographically smallest path from src to dest
        vector<int> path;
        int curr = src;
        path.push_back(curr);

        while (curr != dest) {
            int nextNode = n + 1;
            for (const auto& edge : adj[curr - 1]) {
                int v = edge[0];
                long long w = edge[1];

                if (dist[v] != INF && w + dist[v] == dist[curr]) {
                    if (v < nextNode) {
                        nextNode = v;
                    }
                }
            }
            curr = nextNode;
            path.push_back(curr);
        }

        return path;
    }
};