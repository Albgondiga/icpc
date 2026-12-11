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
#define cln '\n'
#define ce ' '

#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 
using namespace __gnu_pbds; 
  
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update> 

#define debug 1
#define ifd if (debug)

const int MOD =1e9+7;
vector<ll> dp;

ll f(int n) {
    if (n == 1) return 0LL;
    if (n == 2) return 1LL;
    if (dp[n] == -1) dp[n] = (((n-1)*((f(n-2)+f(n-1)) % MOD)) % MOD);
    return dp[n];
}

int main() {

    cin.tie(0);
    ios_base::sync_with_stdio(false);

    int n; cin>>n;
    dp.assign(n+1, -1);
    cout<<f(n)<<cln;

    return 0;
}