#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 1e9+7, N = 1e6;
ll fact[N+1], inv[N+1];
int n, k;
ll binpow(ll a, ll b, ll m){
    ll r = 1;
    while(b){
        if(b&1) r = r*a % m;
        a = a*a % m;
        b>>=1;
    }
    return r;
}
void build(){
    fact[0] = 1;
    for(ll i=1; i<=N; i++) fact[i] = i * fact[i-1] % MOD;
    inv[N] = binpow(fact[N], MOD-2, MOD);
    for(ll i=N; i>=1; i--) inv[i-1] = i * inv[i] % MOD;
}
ll nCr(ll n, ll k){
    if(k<0 || k> n) return 0;
    return fact[n] * inv[k] % MOD * inv[n-k] % MOD;
}
void solve(){
    ll r = 0;
    for (int i=0; i<=k; i++){
        ll term = nCr(k, i) * binpow(k-i, n, MOD) % MOD;
        if(i & 1){
            r = r - term + MOD;
        }else{
            r = r + term;
        }
        if(r>=MOD) r-=MOD;
    }
    cout << r << '\n';
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    build();
    cin>>n>>k;
    solve();
}

