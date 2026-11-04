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

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(false);

    int n, m; cin>>n>>m;
    vector<vector<int>> adj(n+1);
    vector<int> indeg(n+1, 0);
    forn(i, m) {
        int a, b; cin>>a>>b;
        adj[a].pb(b);
        indeg[b]++;
    }

    queue<int> q;
    for (int v = 1; v <= n; v++)
        if (indeg[v] == 0) q.push(v);

    vector<int> orden;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        orden.pb(u);
        for (int v : adj[u]) {
            indeg[v]--;
            if (indeg[v] == 0) q.push(v);
        }
    }

    if (sz(orden) < n) {
        cout<<"IMPOSSIBLE\n";
    } else {
        for (int v : orden) cout<<v<<" ";
        cout<<"\n";
    }

    return 0;
}