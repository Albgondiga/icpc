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

const int MAXN = 1e5 + 1;
vector<int> g[MAXN];
bool vis[MAXN];
int low[MAXN];
int scc[MAXN];   // inicializar en -1
int idx = 0, cant = 0;
stack<int> s;

void dfs(int v) {
    vis[v] = true;
    int tag = low[v] = idx++;
    s.push(v);

    for (int x : g[v]) {
        if (vis[x] and scc[x] > -1) continue;
        if (not vis[x]) dfs(x);
        low[v] = min(low[v], low[x]);
    }

    if (low[v] == tag) {
        while (true) {
            int x = s.top(); s.pop();
            scc[x] = cant;
            if (x == v) break;
        }
        cant++;
    }
}

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(false);

    int n, m; cin>>n>>m;
    forn(i, m) {
        int a, b; cin>>a>>b;
        g[a].pb(b);
    }

    for (int v = 1; v <= n; v++) scc[v] = -1;
    for (int v = 1; v <= n; v++)
        if (not vis[v]) dfs(v);

    cout<<cant<<"\n";
    for (int v = 1; v <= n; v++) cout<<scc[v] + 1<<" ";
    cout<<"\n";

    return 0;
}