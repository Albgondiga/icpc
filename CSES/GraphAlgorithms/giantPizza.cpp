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

const int MAXN = 2e5 + 5;   // 2 literales por ingrediente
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

// ingrediente x (desde 1) con signo c -> nodo del literal
int lit(char c, int x) {
    return 2 * (x - 1) + (c == '+' ? 0 : 1);
}

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(false);

    int n, m; cin>>n>>m;
    forn(i, n) {
        char c1, c2;
        int x1, x2;
        cin>>c1>>x1>>c2>>x2;
        int a = lit(c1, x1), b = lit(c2, x2);
        // (a or b)  =>  not a -> b,  not b -> a
        g[a ^ 1].pb(b);
        g[b ^ 1].pb(a);
    }

    int V = 2 * m;
    forn(v, V) scc[v] = -1;
    forn(v, V) if (not vis[v]) dfs(v);

    vector<char> res(m);
    forn(i, m) {
        if (scc[2*i] == scc[2*i + 1]) {
            cout<<"IMPOSSIBLE\n";
            return 0;
        }
        res[i] = (scc[2*i] < scc[2*i + 1]) ? '+' : '-';
    }

    forn(i, m) cout<<res[i]<<" ";
    cout<<"\n";

    return 0;
}