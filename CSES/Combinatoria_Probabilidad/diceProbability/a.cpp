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
typedef long double ld;
typedef pair<int, int> ii;
typedef pair<ll,ll> pll;
#define cln '\n'
#define ce ' '

#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 
using namespace __gnu_pbds; 
  
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update> 

#define debug 1
#define ifd if (debug)

int n, a, b;

// dp[i][s]: probabilidad de que la suma sea s despues de i tiros
ld dp[101][601];

ld f(int i, int s) {
    if (i == 0) return ((s == 0) ? 1.0 : 0.0);
    if (dp[i][s] == -1) {
        ld ans = 0;
        for (int d = 1; d <= 6; d++) {
            if (s - d < 0) continue;
            ans += (ld)1/(ld)6 * f(i-1, s-d);
        }
        dp[i][s] = ans;
    }
    return dp[i][s];
}

int main() {

    cin.tie(0);
    ios_base::sync_with_stdio(false);

    forn(i, 101) forn(s, 601) dp[i][s] = -1;

    cin>>n>>a>>b;
    ld ans = 0;
    for (int s = a; s <= b; s++) ans += f(n, s);
    cout<<setprecision(6)<<fixed<<ans<<cln;

    return 0;
}
