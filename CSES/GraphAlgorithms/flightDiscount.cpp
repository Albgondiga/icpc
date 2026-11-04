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

const ll INF = 1e18;

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(false);

    int n, m; cin>>n>>m;
    vector<vector<pair<int,int>>> adj(n+1);
    forn(i,m) {
        int a, b; ll c; cin>>a>>b>>c;
        adj[a].push_back({b, c});
    }

    vector<array<ll, 2>> dist(n+1, {INF, INF});

    // (distancia, ciudad, cupon usado)
    priority_queue<tuple<ll,int,int>> pq;
    dist[1][0] = 0;
    pq.push({0, 1, 0});
    while (!pq.empty()) {
        auto [d, u, k] = pq.top(); pq.pop();
        d *= -1;
        if (d > dist[u][k]) continue; // processed
        for (auto [v, c] : adj[u]) {
            // vuelo normal, mismo estado del cupón
            if (d + c < dist[v][k]) {
                dist[v][k] = d + c;
                pq.push({-dist[v][k], v, k});
            }
            // usar el cupon (solo si no se ha usado)
            if (k == 0 and d + c / 2 < dist[v][1]) {
                dist[v][1] = d + c / 2;
                pq.push({-dist[v][1], v, 1});
            }
        }
    }

    cout << dist[n][1] << "\n";

    return 0;
}