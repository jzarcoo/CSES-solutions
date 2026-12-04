#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 1e9+7;
constexpr int N = 1e6 * 2;
ll binpow(ll a, ll b, ll m){
    ll r = 1;
    while(b){
        if(b&1) r = r*a % m;
        a = a* a % m, b>>=1;
    }
    return r;
}
ll fact[N+1], inv[N+1];
void build(){
    fact[0] = 1;
    for(ll i=1; i<=N; i++) fact[i] = i * fact[i-1] % MOD;
    inv[N] = binpow(fact[N], MOD-2, MOD);
    for(ll i=N; i>=1; i--) inv[i-1] = i* inv[i] % MOD;
}
ll nCr(ll n, ll k){
    if(k < 0 || k> n) return 0;
    return fact[n] * inv[k] % MOD * inv[n-k] % MOD;
}
ll pascal(ll r1, ll c1, ll r2, ll c2){
    ll dr = r2 - r1;
    ll dc = c2 - c1;
    return nCr(dr+dc, dr);
}
int n, m;
vector<pair<int,int>> ts;
void solve(){
    sort(ts.begin(), ts.end());
    ts.emplace_back(n, n);
    vector<ll> ways(m + 1, 0);
    for(int i=0; i<=m; i++){
        auto [r, c] = ts[i];
        ways[i] = pascal(1, 1, r, c);
        for(int j = 0 ; j< i; j++){
            ll bad = ways[j] * pascal(ts[j].first, ts[j].second, r, c) % MOD;
            ways[i] = ways[i] - bad + MOD;
            if(ways[i] >= MOD) ways[i] -= MOD;
        }
    }
    cout << ways[m] << '\n';
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    build();
    cin>>n>>m;
    for(int i=0,r,c; i<m; i++) {
        cin>>r>>c;
        ts.emplace_back(r, c);
    }
    solve();
}

