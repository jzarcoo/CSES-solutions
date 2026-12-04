#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
#define sz(z)(int)z.size()
const int N = 2e5;
const ll NEG = LLONG_MIN / 4;
struct Line{
    ll a, b;
    ll operator()(ll x) const{
        return a*x+b;
    }
};
struct LiChao{
    int L, R;
    vector<Line> t;
    LiChao(int L, int R)
    : L(L), R(R), t(4*(R-L+1), Line{0, NEG})
    {}
    void add(int v, int tl, int tr, Line nw){
        int tm = tl + (tr-tl)/2;
        bool lef = nw(tl) > t[v](tl);
        bool mid = nw(tm) > t[v](tm);
        if(mid) swap(t[v], nw);
        if(tl == tr) return;
        if(lef != mid) add(2*v, tl, tm, nw);
        else add(2*v+1, tm+1, tr, nw);
    }
    void add(ll a, ll b){
        add(1, L, R, {-a, -b});
    }
    ll query(int v, int tl, int tr, ll x){
        ll res = t[v](x);
        if (tl == tr) return res;
        int tm = tl + (tr-tl)/2;
        if(x<=tm) return max(res, query(2*v, tl, tm, x));
        return max(res, query(2*v+1, tm+1, tr, x));
    }
    ll query(ll x){
        return -query(1, L, R, x);
    }
};
int n;
ll x, s[N+1], f[N+1];
/*
 * MINIMO para matar al monstruo i al final
 * dp[i] = min j < i t.q. dp[j] + f[j] * s[i]
 */
ll dp[N+1];
void solve(){
    LiChao tree(1, 1e6);
    tree.add(x, 0);
    for(int i=1; i<=n; i++){
        dp[i] = tree.query(s[i]);
        tree.add(f[i], dp[i]);
    }
    cout << dp[n] << '\n';
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n>>x;
    for(int i=1; i<=n; i++) cin>>s[i];
    for(int i=1; i<=n; i++) cin>>f[i];
    solve();
}

