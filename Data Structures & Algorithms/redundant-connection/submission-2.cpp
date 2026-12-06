//O(V+E) TC 
class Solution {
    vector<bool> visit;
    vector<vector<int>> adj;
    unordered_set<int> cycle;
    int cycleStart;
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        adj.resize(n + 1);
        for (auto& edge : edges) {
            int u = edge[0], v = edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        visit.resize(n + 1, false);
        cycleStart = -1;
        dfs(1, -1);

        for (int i = edges.size() - 1; i >= 0; i--) {
            int u = edges[i][0], v = edges[i][1];
            if (cycle.count(u) && cycle.count(v)) {
                return {u, v};
            }
        }
        return {};
    }

private:
    bool dfs(int node, int par) {
        if (visit[node]) {
            cycleStart = node;
            return true;
        }
        visit[node] = true;
        for (int nei : adj[node]) {
            if (nei == par) continue;
            if (dfs(nei, node)) {
                if (cycleStart != -1) cycle.insert(node);
                if (node == cycleStart) {
                    cycleStart = -1;
                }
                return true;
            }
        }
        return false;
    }
};
// class Solution {
// private:
//     bool hasCycle(int node, int parent, vector<int>& vis, vector<vector<int>>& adj) {
//         vis[node] = 1;

//         for (int neigh : adj[node]) {
//             if (!vis[neigh]) {
//                 if (hasCycle(neigh, node, vis, adj)) {
//                     return true;
//                 }
//             } else if (neigh != parent) {
//                 return true;
//             }
//         }
//         return false;
//     }

// public:
//     vector<int> findRedundantConnection(vector<vector<int>>& edges) {
//         int n = edges.size();
//         vector<vector<int>> adj(n + 1);

//         for (auto& it : edges) {
//             int u = it[0];
//             int v = it[1];

//             adj[u].push_back(v);
//             adj[v].push_back(u);

//             vector<int> vis(n + 1, 0);
//             //-1 is passed to determine that node has no parent
//             if (hasCycle(u, -1, vis, adj)) {
//                 return it;
//             }
//         }

//         return {};
//     }
// };