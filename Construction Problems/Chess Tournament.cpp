#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> ii;
#define sz(z)(int)z.size()
int n;
priority_queue<ii> pq;
vector<ii> g;
inline void fail(){
    cout << "IMPOSSIBLE\n";
    exit(0);
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    for(int i=1; i<=n; i++){
        int x; cin>>x;
        if(x > 0)
            pq.emplace(x, i);
    }
    while(!pq.empty()){
        auto [d, v] = pq.top(); pq.pop();
        if (sz(pq) < d) fail();
        vector<ii> tmp; tmp.reserve(d);
        while(d--){
            auto [d2, v2] = pq.top(); pq.pop();
            g.emplace_back(v, v2);
            if(d2 != 1)
                tmp.emplace_back(d2 - 1, v2);
        }
        for(auto &[d, u] : tmp){
            pq.emplace(d, u);
        }
    }
    if (!pq.empty()) fail();
    cout << sz(g) << '\n';
    for(const auto &[a, b] : g){
        cout << a << ' ' << b << '\n';
    }
}
