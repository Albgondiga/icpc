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
typedef pair<int, ll> ii;

#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 
using namespace __gnu_pbds; 
  
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update> 

#define debug 1
#define ifd if (debug)

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(false);

    int n, m, k; cin>>n>>m>>k;
    vector<vector<ii>> adj(n+1); 
    forn(i, m) {
        int a, b; ll c; cin>>a>>b>>c;
        adj[a].pb({b, c});
    }

    vector<int> cnt(n+1, 0);       // cuántas veces salió cada nodo
    vector<ll> ans;
    // (distancia, nodo), min-heap
    priority_queue<pair<ll,int>> pq;
    pq.push({0, 1});
    while (!pq.empty() and sz(ans) < k) {
        auto [d, u] = pq.top(); pq.pop();
        d *= -1;
        if (cnt[u] >= k) continue;  // ya tiene sus k caminos
        cnt[u]++;
        if (u == n) ans.pb(d);
        fore(e, adj[u]) {
            pq.push({-(d + e.snd), e.fst});
        }
    }

    forn(i, k) cout<<ans[i]<<" ";

    return 0;
}