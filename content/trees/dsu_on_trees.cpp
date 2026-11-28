const int N = 1e5 + 5;
vector<int>adj[N];
int sz[N], col[N], res[N];
bool big[N];

void getsz(int v, int p){
    sz[v] = 1;
    for(auto u : adj[v]) {
        if(u == p) continue;
        getsz(u, v);
        sz[v] += sz[u];
    }
}

void add(int v, int p, int x){
    res[ col[v] ] += x;
    for(auto u: adj[v]) {
        if(u == p || big[u]) continue;
        add(u, v, x);
    }
}

void dfs(int v, int p, bool keep){
    int mx = -1, bigChild = -1;
    for(auto u : adj[v]) {
        if(u == p || sz[u] < mx) continue;
        mx = sz[u], bigChild = u;
    }

    for(auto u : adj[v]) {
        if(u == p || u == bigChild) continue;
        dfs(u, v, 0);  // run a dfs on small childs and clear them from cnt
    }
    
    if(bigChild != -1) {
        dfs(bigChild, v, 1);
        big[bigChild] = 1;  // bigChild marked as big and not cleared from cnt
    }

    add(v, p, 1);

    // now cnt[c] is the number of vertices in subtree of vertex v that has color c. You can answer the queries easily.

    if(bigChild != -1) big[bigChild] = 0;
    if(keep == 0) add(v, p, -1);
}
