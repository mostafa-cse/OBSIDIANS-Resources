struct DirectedReachability {
    int n, timer = 0, sccCnt = 0;
    vector<vector<int>> g;
    vector<int> tin, low, scc, st;
    vector<bool> onStack;
    vector<bitset<205>> reach; // 205 is numbers of Node in the graph

    DirectedReachability(int nodes, const vector<vector<int>>& adj)
        : n(nodes), g(adj), tin(nodes, -1), low(nodes, -1),
          scc(nodes, -1), onStack(nodes, false) {
        for (int i = 0; i < n; ++i) {
            if (tin[i] == -1) dfs(i);
        }
        buildBitsets();
    }

    void dfs(int u) {
        tin[u] = low[u] = timer++;
        st.push_back(u);
        onStack[u] = true;

        for (int v : g[u]) {
            if (tin[v] == -1) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (onStack[v]) {
                low[u] = min(low[u], tin[v]);
            }
        }
        if (low[u] == tin[u]) {
            while (true) {
                int v = st.back();
                st.pop_back();
                onStack[v] = false;
                scc[v] = sccCnt;
                if (v == u) break;
            }
            sccCnt++;
        }
    }

    void buildBitsets() {
        reach.resize(sccCnt);
        vector<vector<int>> compNodes(sccCnt);
        for (int u = 0; u < n; ++u) {
            compNodes[scc[u]].push_back(u);
        }
        // Tarjan assigns scc IDs in reverse topological order:
        // for every edge u -> v, scc[v] <= scc[u].
        for (int c = 0; c < sccCnt; ++c) {
            reach[c].set(c);
            for (int u : compNodes[c]) {
                for (int v : g[u]) {
                    reach[c] |= reach[scc[v]];
                }
            }
        }
    }
    // O(1) reachability query!
    bool canReach(int u, int v) const {
        return reach[scc[u]][scc[v]];
    }
};
