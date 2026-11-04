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

    int n; cin>>n;
    vector<int> t(n+1);
    for (int i = 1; i <= n; i++) cin>>t[i];

    vector<int> state(n+1, 0), ans(n+1, 0);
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
            int L = sz(path) - i;
            for (int j = i; j < sz(path); j++) {
                ans[path[j]] = L;
                state[path[j]] = 2;
            }
            path.resize(i);                // queda solo la cola
        }
        for (int j = sz(path) - 1; j >= 0; j--) {   // cola, de atrás hacia adelante
            int u = path[j];
            ans[u] = ans[t[u]] + 1;
            state[u] = 2;
        }
    }

    for (int i = 1; i <= n; i++) cout<<ans[i]<<" ";
    cout<<"\n";

    return 0;
}