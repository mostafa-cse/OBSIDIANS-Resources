int n, m, timer = 0;
vector<vector<int>> adj;
vector<int> tin, low;
vector<bool> vis, is_ap;
vector<pair<int, int>> bridges;
void dfs(int u, int p = -1) {
    vis[u] = true;
    tin[u] = low[u] = ++timer;
    int children = 0;
    bool par_skip = false;

    for (int v : adj[u]) {
        if (v == p && !par_skip) {
            par_skip = true;
            continue;
        }
        if (vis[v]) {
            low[u] = min(low[u], tin[v]);
        } else {
            dfs(v, u);
            low[u] = min(low[u], low[v]);

            // Bridge Edge
            if (low[v] > tin[u]) {
                bridges.push_back({min(u, v), max(u, v)});
            }
            // Non-root Articulation Point
            if (p != -1 && low[v] >= tin[u]) {
                is_ap[u] = true;
            }
            ++children;
        }
    }
    if (p == -1 && children > 1) {
        is_ap[u] = true;
    }
}
