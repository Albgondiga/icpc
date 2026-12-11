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
typedef pair<ll,ll> pll;
#define cln '\n'
#define ce ' '

#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 
using namespace __gnu_pbds; 
  
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update> 

#define debug 1
#define ifd if (debug)

const int N=1e6+5;
const int MOD =1e9+7;
vector<ll> f(N);
vector<ll> I(N);
ll exp(ll base, ll exp) {
    ll r=1;
    while (exp) {
        if (exp%2) r=r*base%MOD;
        base=base*base%MOD;
        exp/=2;
    }
    return r;
}
ll choose (int a, int b) {
    return (((f[a]*I[b])%MOD)*I[a-b])%MOD;
}

int main() {

    cin.tie(0);
    ios_base::sync_with_stdio(false);

    f[0]=1;
    forr(i, 1, N) f[i]=(f[i-1]*i)%MOD;
    I[N-1] = exp(f[N-1], MOD-2);
    for(ll i=N-1; i>0; i--) I[i-1]=(I[i]*i)%MOD;

    int n; cin>>n;
    if (n % 2) {
        cout<<0<<cln;
        return 0;
    }
    n /= 2;
    ll ans = (choose(2*n, n) * exp(n + 1, MOD - 2)) % MOD;
    cout<<ans<<cln;
    
    return 0;
}
