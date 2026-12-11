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
    
    string s; cin>>s;
    vector<ll> freq(27, 0);
    for (char c : s) freq[c-'a']++;
    
    ll ans = 1;
    for (ll x : freq) if (x) {
        ans *= I[x];
        ans %= MOD;
    } 
    ans *= f[s.size()];
    ans %= MOD;

    cout<<ans<<cln;

    return 0;
}