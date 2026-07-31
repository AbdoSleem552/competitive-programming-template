struct MCMF {
    struct Edge {
        int to;
        ll cap, flow, cost;
        int rev;
    };

    int n;
    vector<vector<Edge>> adj;
    const ll INF = 1e18;

    MCMF(int n) : n(n), adj(n) {}

    // Adds a directed edge with a cost per unit of flow
    void add_edge(int from, int to, ll cap, ll cost) {
        adj[from].push_back({to, cap, 0, cost, (int)adj[to].size()});
        adj[to].push_back({from, 0, 0, -cost, (int)adj[from].size() - 1});
    }

    // Returns {total_flow, total_cost}
    pair<ll, ll> min_cost_max_flow(int s, int t) {
        ll flow = 0, cost = 0;
        vector<ll> dist(n);
        vector<int> parent_node(n), parent_edge(n);
        vector<bool> in_queue(n);

        while (true) {
            fill(dist.begin(), dist.end(), INF);
            fill(in_queue.begin(), in_queue.end(), false);
            
            queue<int> q;
            dist[s] = 0;
            q.push(s);
            in_queue[s] = true;

            // SPFA to find the cheapest augmenting path
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                in_queue[u] = false;

                for (int i = 0; i < adj[u].size(); i++) {
                    auto& edge = adj[u][i];
                    if (edge.cap - edge.flow > 0 && dist[edge.to] > dist[u] + edge.cost) {
                        dist[edge.to] = dist[u] + edge.cost;
                        parent_node[edge.to] = u;
                        parent_edge[edge.to] = i;
                        
                        if (!in_queue[edge.to]) {
                            q.push(edge.to);
                            in_queue[edge.to] = true;
                        }
                    }
                }
            }

            // If the sink is unreachable, we've found the max flow
            if (dist[t] == INF) break;

            // Find the maximum flow we can push along this cheapest path
            ll push = INF;
            int curr = t;
            while (curr != s) {
                int p = parent_node[curr];
                int idx = parent_edge[curr];
                push = min(push, adj[p][idx].cap - adj[p][idx].flow);
                curr = p;
            }

            // Augment the flow and update costs
            curr = t;
            while (curr != s) {
                int p = parent_node[curr];
                int idx = parent_edge[curr];
                int rev_idx = adj[p][idx].rev;
                
                adj[p][idx].flow += push;
                adj[curr][rev_idx].flow -= push;
                cost += push * adj[p][idx].cost;
                
                curr = p;
            }
            flow += push;
        }

        return {flow, cost};
    }
};
