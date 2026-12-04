#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
#define sz(z)(int)z.size()
const int N = 2e5;
struct Line{
    ll a, b;
    ll operator()(ll x) const{
        return a*x+b;
    }
};
struct CHT{
    vector<Line> h; int p = 0;
    static bool bad(const Line &l0, const Line& l1, const Line& l2){
        return (lll) (l2.b - l0.b) * (l0.a - l1.a) 
            <= (lll) (l1.b - l0.b) * (l0.a - l2.a);
    }
    void add(ll a, ll b){
        Line l{a, b};
        while(!h.empty() && h.back().a == a){
            if(h.back().b <= b) return;
            h.pop_back();
        }
        while(sz(h)>=2 && 
              bad(h[sz(h)-2], h.back(), l)){
            h.pop_back();
        }
        p = max(0, min(p, sz(h) - 1));
        h.push_back(l);
    }
    ll query(ll x){
        while(p+1 < sz(h) &&
              h[p+1](x) <= h[p](x)){
            p++;
        }
        return h[p](x);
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
    CHT cht;
    cht.add(x, 0);
    for(int i=1; i<=n; i++){
        dp[i] = cht.query(s[i]);
        cht.add(f[i], dp[i]);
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

