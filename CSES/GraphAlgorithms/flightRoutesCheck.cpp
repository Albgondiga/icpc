#include <bits/stdc++.h>
using namespace std; 
#define forr(i, a, b) for (int i=a; i<b; i++)
#define forn(i, n) forr(i, 0, n)
#define sz(v) (int(v.size()))
#define all(v) begin(v), end(v)
#define pb push_back
#define pp pop_back
#define fst first
#define snd second
#define fore(e,c) for(const auto &e : (c))
typedef long long ll;
typedef pair<int, int> ii;

#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 
using namespace __gnu_pbds; 
  
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update> 

#define debug 1
#define ifd if (debug)

int n, m;

vector<bool> bfs(const vector<vector<int>>& g, int src) {
    vector<bool> vis(n+1, false);
    queue<int> q;
    vis[src] = true;
    q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) {
            if (vis[v]) continue;
            vis[v] = true;
            q.push(v);
        }
    }
    return vis;
}

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(false);

    cin>>n>>m;
    vector<vector<int>> adj(n+1), radj(n+1);   // normal e invertido
    forn(i, m) {
        int a, b; cin>>a>>b;
        adj[a].pb(b);
        radj[b].pb(a);
    }

    vector<bool> ida = bfs(adj, 1);
    for (int v = 1; v <= n; v++) {
        if (not ida[v]) {
            cout<<"NO\n"<<1<<" "<<v<<"\n";
            return 0;
        }
    }

    vector<bool> vuelta = bfs(radj, 1);
    for (int v = 1; v <= n; v++) {
        if (not vuelta[v]) {
            cout<<"NO\n"<<v<<" "<<1<<"\n";
            return 0;
        }
    }

    cout<<"YES\n";

    return 0;
}