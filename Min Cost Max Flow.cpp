const int INF = 1e9;
struct Edge {
    int v;
    int wt;
    int cost;
    int rwt;
};
struct MCMF {
    int total_nodes;
    vector<vector<Edge>> adj;
    vector<int> dist, pot, ptr;
    vector<bool> vis;
    bool has_neg_cost;

    MCMF(int nodes)
        : total_nodes(nodes),
          adj(nodes),
          dist(nodes),
          pot(nodes, 0),
          ptr(nodes),
          vis(nodes),
          has_neg_cost(false) {}

    void add_edge(int u, int v, int wt, int cost) {
        if (cost < 0) has_neg_cost = true;
        adj[u].push_back({v, wt, cost, (int)adj[v].size()});
        adj[v].push_back({u, 0, -cost, (int)adj[u].size() - 1});
    }

    void init_potentials(int s) {
        fill(pot.begin(), pot.end(), INF);
        vector<bool> in_queue(total_nodes, false);
        queue<int> q;

        pot[s] = 0;
        q.push(s);
        in_queue[s] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            in_queue[u] = false;

            for (const auto& e : adj[u]) {
                if (e.wt > 0 && pot[u] + e.cost < pot[e.v]) {
                    pot[e.v] = pot[u] + e.cost;
                    if (!in_queue[e.v]) {
                        q.push(e.v);
                        in_queue[e.v] = true;
                    }
                }
            }
        }
    }

    bool dijkstra(int s, int t) {
        fill(dist.begin(), dist.end(), INF);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[s] = 0;
        pq.push({0, s});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;

            for (const auto& e : adj[u]) {
                if (e.wt > 0 && pot[e.v] != INF) {
                    int ncost = d + e.cost + pot[u] - pot[e.v];
                    if (ncost < dist[e.v]) {
                        dist[e.v] = ncost;
                        pq.push({ncost, e.v});
                    }
                }
            }
        }
        return dist[t] != INF;
    }

    int dfs(int u, int t, int pushed) {
        if (u == t || pushed == 0) return pushed;
        vis[u] = true;
        int total = 0;
        for (int& cid = ptr[u]; cid < (int)adj[u].size(); ++cid) {
            auto& [v, wt, cost, rwt] = adj[u][cid];
            if (!vis[v] && wt > 0 && dist[v] != INF && cost + pot[u] - pot[v] == 0) {
                int tr = dfs(v, t, min(pushed - total, wt));
                if (tr > 0) {
                    wt -= tr;
                    adj[v][rwt].wt += tr;
                    total += tr;
                    if (total == pushed) break;
                }
            }
        }
        vis[u] = false;
        return total;
    }

    pair<int, int> min_cost_max_flow(int s, int t, int max_f = INF, bool stop_on_pos = false) {
        fill(pot.begin(), pot.end(), 0);
        if (has_neg_cost) init_potentials(s);

        int flow = 0;
        int min_cost = 0;

        while (flow < max_f && dijkstra(s, t)) {
            for (int i = 0; i < total_nodes; ++i) {
                if (dist[i] != INF) pot[i] += dist[i];
            }

            if (stop_on_pos && pot[t] - pot[s] >= 0) break;

            fill(ptr.begin(), ptr.end(), 0);
            fill(vis.begin(), vis.end(), false);
            int pushed = dfs(s, t, max_f - flow);
            if (pushed == 0) break;

            flow += pushed;
            min_cost += pushed * (pot[t] - pot[s]);
        }
        return {flow, min_cost};
    }
};
/*
 * MCMF Usage: auto [flow, cost] = mcmf.min_cost_max_flow(...);
 * 1. Min-Cost Max-Flow : edge( cost)   | (s, t)            -> ans: cost
 * 2. Min-Cost K-Flow   : edge( cost)   | (s, t, K)         -> if (flow == K) ans: cost
 * 3. Max-Cost Max-Flow : edge(-cost)   | (s, t)            -> ans: -cost
 * 4. Max Profit (any F): edge(-profit) | (s, t, INF, true) -> ans: -cost
 * Tip: Use `#define int long long` + `const int INF = 1e18;` for large costs.
 */
