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

const int MOD = 1e9 + 7;
const ll INF = LLONG_MAX / 4;

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(false);

    int n, m; cin>>n>>m;
    vector<vector<ii>> adj(n+1);   // (destino, precio)
    forn(i, m) {
        int a, b; ll c; cin>>a>>b>>c;
        adj[a].pb({b, c});
    }

    vector<ll> dist(n+1, INF);
    vector<int> cnt(n+1, 0), mn(n+1, 0), mx(n+1, 0);
    dist[1] = 0;
    cnt[1] = 1;   // mn[1] = mx[1] = 0 vuelos
    priority_queue<pair<ll,int>> pq;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        d *= -1;
        if (d > dist[u]) continue;   // entrada vieja
        for (auto [v, c] : adj[u]) {
            ll nd = d + c;
            if (nd < dist[v]) {
                dist[v] = nd;
                cnt[v] = cnt[u];
                mn[v] = mn[u] + 1;
                mx[v] = mx[u] + 1;
                pq.push({-nd, v});
            } else if (nd == dist[v]) {
                cnt[v] = (cnt[v] + cnt[u]) % MOD;
                mn[v] = min(mn[v], mn[u] + 1);
                mx[v] = max(mx[v], mx[u] + 1);
            }
        }
    }

    cout<<dist[n]<<" "<<cnt[n]<<" "<<mn[n]<<" "<<mx[n]<<"\n";

    return 0;
}