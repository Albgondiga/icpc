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
    if (b < 0 or b > a) return 0;
    return (((f[a]*I[b])%MOD)*I[a-b])%MOD;
}

int main() {

    cin.tie(0);
    ios_base::sync_with_stdio(false);

    f[0]=1;
    forr(i, 1, N) f[i]=(f[i-1]*i)%MOD;
    I[N-1] = exp(f[N-1], MOD-2);
    for(ll i=N-1; i>0; i--) I[i-1]=(I[i]*i)%MOD;

    int n; string s; cin>>n>>s;

    // k = '(' abiertos
    int k = 0;
    for (char c : s) {
        k += ((c == '(') ? 1 : -1);
        if (k < 0) { 
            cout<<0<<cln; 
            return 0; 
        }
    }

    /**
     * Hay que bajar de k a 0 con r = n - |s| espacios:
     * Necesitamos o '(' y c ')' con o + c = r and k + o - c = 0
     *  => o = (r - k) / 2.
     * Si r < k o r - k es impar, no se puede hacer valido.
     */
    int r = n - (int)s.size();
    if ((r < k) or ((r-k) % 2)) { 
        cout<<0<<cln; 
        return 0; 
    }
    int o = (r - k)/2;

    // Poner los o '(' en los r espacios restantes
    ll total = choose(r, o);

    // Explicación no del todo clara (inversión de libro):
    /**
     * Bad endings (those that go below height 0):
     * mirror the part before the first touch of -1.
     * The start k goes to -(k+2) and the end stays at 0.
     * A path that rises from -(k+2) to 0 in r steps has
     * exactly o - 1 ')', and choosing where they go gives
     * C(r, o - 1). Each bad path gives exactly one of these
     * and vice versa, so they are counted the same.
     */
    ll malos = choose(r, o - 1);
    
    cout << (total - malos + MOD) % MOD << '\n';

    return 0;
}
