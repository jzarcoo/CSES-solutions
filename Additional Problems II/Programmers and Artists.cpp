#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<ll> vll;
#define all(z)z.begin(),z.end()
#define rall(z)z.rbegin(),z.rend()
#define endl '\n'
#define sz(z)(int)z.size()
const int N = 2e5;
int n, np, na;
int p[N], a[N];
void solve(){
    vector<pair<ll, int>> ds(n);
    for(int i=0; i<n; i++){
        ds[i] = {p[i] - a[i], i};
    }
    sort(rall(ds));
    vll prefix(n+1), suffix(n+1);
    priority_queue<ll, vll, greater<ll>> pq;
    ll sp = 0, sa = 0;

    if (np == 0) goto taga;
    for(int i=0; i<n; i++){
        auto [_, j] = ds[i];
        sp += p[j];
        pq.push(p[j]);
        if(sz(pq) > np){
            sp -= pq.top(); pq.pop();
        }
        prefix[i+1] = sp;
    }
taga: 
    if (na == 0) goto tagr;
    while(sz(pq))pq.pop();
    for(int i=n-1; i>=0; i--){
        auto [_, j] = ds[i];
        sa += a[j];
        pq.push(a[j]);
        if(sz(pq) > na){
            sa -= pq.top(); pq.pop();
        }
        suffix[i] = sa;
    }
tagr:
    ll ans = 0;
    for(int k=0; k <= n; k++){
        ans = max(ans, prefix[k] + suffix[k]);
    }
    cout << ans << endl;
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>np>>na>>n;
    for(int i=0; i<n; i++){
        cin>>p[i]>>a[i];
    }
    solve();
}
