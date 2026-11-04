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

const int LOG = 18;   // 2^18 > 2e5, las profundidades son < n
int n, q;
vector<vector<int>> up;

int jump(int x, int k) {
    forn(j, LOG)
        if (k >> j & 1) x = up[j][x];
    return x;
}

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(false);

    cin>>n>>q;
    vector<int> t(n+1);
    for (int i = 1; i <= n; i++) cin>>t[i];

    // binary lifting
    up.assign(LOG, vector<int>(n+1));
    for (int i = 1; i <= n; i++) up[0][i] = t[i];
    for (int j = 1; j < LOG; j++)
        for (int i = 1; i <= n; i++)
            up[j][i] = up[j-1][ up[j-1][i] ];

    // ciclos y colas
    vector<int> state(n+1, 0), dep(n+1, 0), root(n+1), cid(n+1, -1), pos(n+1, 0);
    vector<int> clen;
    for (int s = 1; s <= n; s++) {
        if (state[s] != 0) continue;
        vector<int> path;
        int v = s;
        while (state[v] == 0) {
            state[v] = 1;
            path.pb(v);
            v = t[v];
        }
        if (state[v] == 1) {               // ciclo nuevo que empieza en v
            int i = 0;
            while (path[i] != v) i++;
            int id = sz(clen);
            clen.pb(sz(path) - i);
            for (int j = i; j < sz(path); j++) {
                int u = path[j];
                dep[u] = 0;
                root[u] = u;
                cid[u] = id;
                pos[u] = j - i;
                state[u] = 2;
            }
            path.resize(i);                // queda solo la cola
        }
        for (int j = sz(path) - 1; j >= 0; j--) {   // cola, de atrás hacia adelante
            int u = path[j];
            dep[u] = dep[t[u]] + 1;
            root[u] = root[t[u]];
            state[u] = 2;
        }
    }

    // consultas
    while (q--) {
        int a, b; cin>>a>>b;
        int ans;
        if (cid[root[a]] != cid[root[b]]) {
            ans = -1;
        } else if (dep[b] == 0) {
            int r = root[a];
            int L = clen[cid[b]];
            ans = dep[a] + (pos[b] - pos[r] + L) % L;
        } else if (dep[a] >= dep[b] and jump(a, dep[a] - dep[b]) == b) {
            ans = dep[a] - dep[b];
        } else {
            ans = -1;
        }
        cout<<ans<<"\n";
    }

    return 0;
}