class Solution {
private:
    bool hasCycle(int node, int parent, vector<int>& vis, vector<vector<int>>& adj) {
        vis[node] = 1;

        for (int neigh : adj[node]) {
            if (!vis[neigh]) {
                if (hasCycle(neigh, node, vis, adj)) {
                    return true;
                }
            } else if (neigh != parent) {
                return true;
            }
        }
        return false;
    }

public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        vector<vector<int>> adj(n + 1);

        for (auto& it : edges) {
            int u = it[0];
            int v = it[1];

            adj[u].push_back(v);
            adj[v].push_back(u);

            vector<int> vis(n + 1, 0);
            //-1 is passed to determine that node has no parent
            if (hasCycle(u, -1, vis, adj)) {
                return it;
            }
        }

        return {};
    }
};