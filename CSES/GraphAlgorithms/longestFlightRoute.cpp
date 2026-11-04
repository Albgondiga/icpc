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

const int NEG = -1e9;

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

    vector<int> dp(n+1, NEG), par(n+1, 0);
    dp[1] = 1;

    queue<int> q;
    for (int v = 1; v <= n; v++)
        if (indeg[v] == 0) q.push(v);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dp[u] != NEG and dp[u] + 1 > dp[v]) {
                dp[v] = dp[u] + 1;
                par[v] = u;
            }
            indeg[v]--;
            if (indeg[v] == 0) q.push(v);
        }
    }

    if (dp[n] == NEG) {
        cout<<"IMPOSSIBLE\n";
        return 0;
    }

    vector<int> ruta;
    for (int v = n; v != 0; v = par[v]) ruta.pb(v);
    reverse(all(ruta));

    cout<<sz(ruta)<<"\n";
    for (int v : ruta) cout<<v<<" ";
    cout<<"\n";

    return 0;
}