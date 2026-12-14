#include <vector>
using namespace std;

class Solution {
public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> adj(n + 1), rev_adj(n + 1);
        for (const auto& g : gates) {
            int u = g[0], v = g[1];
            adj[u].push_back(v);
            rev_adj[v].push_back(u);
        }

        // Step 1: Kosaraju's first pass (finish-time order on original graph)
        vector<bool> visited(n + 1, false);
        vector<int> order;
        order.reserve(n);

        auto dfs1 = [&](auto& self, int u) -> void {
            visited[u] = true;
            for (int v : adj[u]) {
                if (!visited[v]) {
                    self(self, v);
                }
            }
            order.push_back(u);
        };

        for (int i = 1; i <= n; ++i) {
            if (!visited[i]) {
                dfs1(dfs1, i);
            }
        }

        // Step 2: Kosaraju's second pass (assign SCC IDs on reversed graph)
        vector<int> scc_id(n + 1, -1);
        int scc_count = 0;

        auto dfs2 = [&](auto& self, int u, int id) -> void {
            scc_id[u] = id;
            for (int v : rev_adj[u]) {
                if (scc_id[v] == -1) {
                    self(self, v, id);
                }
            }
        };

        for (int i = n - 1; i >= 0; --i) {
            int u = order[i];
            if (scc_id[u] == -1) {
                dfs2(dfs2, u, scc_count++);
            }
        }

        // Step 3: Compute out-degree of each SCC in the condensation DAG
        vector<int> scc_out_deg(scc_count, 0);
        vector<int> scc_size(scc_count, 0);
        int rep_node_for_scc = -1;

        for (int u = 1; u <= n; ++u) {
            int su = scc_id[u];
            scc_size[su]++;
            for (int v : adj[u]) {
                int sv = scc_id[v];
                if (su != sv) {
                    scc_out_deg[su]++;
                }
            }
        }

        int sink_scc = -1;
        int sink_count = 0;
        for (int id = 0; id < scc_count; ++id) {
            if (scc_out_deg[id] == 0) {
                sink_scc = id;
                sink_count++;
            }
        }

        // More than one sink SCC means disjoint sinks -> no room is reachable from all
        if (sink_count != 1) {
            return 0;
        }

        for (int u = 1; u <= n; ++u) {
            if (scc_id[u] == sink_scc) {
                rep_node_for_scc = u;
                break;
            }
        }

        // Step 4: Verify all n rooms can reach sink_scc via reversed graph DFS
        fill(visited.begin(), visited.end(), false);
        int reached_count = 0;

        auto dfs_rev = [&](auto& self, int u) -> void {
            visited[u] = true;
            reached_count++;
            for (int v : rev_adj[u]) {
                if (!visited[v]) {
                    self(self, v);
                }
            }
        };

        dfs_rev(dfs_rev, rep_node_for_scc);

        return (reached_count == n) ? scc_size[sink_scc] : 0;
    }
};