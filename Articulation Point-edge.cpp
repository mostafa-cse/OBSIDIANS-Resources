int timer = 0, comp_cnt = 0;
vector<vector<int>> adj;
vector<int> tin, low, comp, st;
vector<bool> vis, is_ap;
vector<pair<int, int>> bridges;
void dfs(int u, int p = -1) {
    vis[u] = true;
    tin[u] = low[u] = ++timer;
    bool par_skip = false;
    int children = 0;

    st.push_back(u); // for 2-ecc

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

            if (low[v] > tin[u]) {
                bridges.push_back({min(u, v), max(u, v)});
            }
            if (p != -1 && low[v] >= tin[u]) {
                is_ap[u] = true;
            }
            ++children;
        }
    }
    if (p == -1 && children > 1) {
        is_ap[u] = true;
    }
    // 2-ECC : super Node creation
    if (low[u] == tin[u]) {
        while (true) {
            int x = st.back();
            st.pop_back();
            comp[x] = comp_cnt;
            if (x == u) break;
        }
        comp_cnt++;
    }
}
