#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
#define mid(l, r) (l) + ((r)- (l)) / 2
const ll NEG = LLONG_MIN / 4;
struct Line{
    ll a, b;
    ll operator()(ll x) const{
        return a * x + b;
    }
};
struct LiChao{
    int L, R;
    vector<Line> t;
    LiChao(int L, int R)
    : L(L), R(R), t(4 * (R-L+1), Line{0,NEG})
    {}
    void add(int v, int tl, int tr, Line nw){
        int tm = mid(tl, tr);
        bool l = nw(tl) > t[v](tl);
        bool m = nw(tm) > t[v](tm);
        if (m) swap(t[v], nw);
        if(tl == tr) return;
        if (l != m) add(2*v, tl, tm, nw);
        else add(2*v+1, tm+1, tr, nw);
    }
    void add_seg(int v, int tl, int tr, int ql, int qr, Line nw){
        if (ql > tr || tl > qr) return;
        if(ql <= tl && tr <= qr){
            add(v, tl, tr, nw);
            return;
        }
        int tm = mid(tl, tr);
        add_seg(2*v, tl, tm, ql, qr, nw);
        add_seg(2*v+1, tm+1, tr, ql, qr, nw);
    }
    void add_segment(ll a, ll b, int ql, int qr) {
        add_seg(1, L, R, ql, qr, {a,b});
    }
    ll query(int v, int tl, int tr, ll x){
        ll res = t[v](x);
        if (tl == tr) return res;
        int tm = mid(tl, tr);
        if (x <= tm) return max(res, query(2*v, tl, tm, x));
        return max(res, query(2*v+1, tm+1, tr, x));
    }
    ll query(ll x){
        ll res = query(1, L, R, x);
        return res == NEG ? -1 : res;
    }
};
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    int n, m; cin>>n>>m;
    LiChao tree(0, m);
    for(int i=0; i<n; i++){
        ll x1, y1, x2, y2; cin>>x1>>y1>>x2>>y2;
        ll slope = (y2 - y1) / (x2 - x1);
        ll b = y2 - slope * x2;
        tree.add_segment(slope, b, x1, x2);
    }
    for(int i=0; i<=m; i++){
        cout << tree.query(i) << " \n"[i==m];
    }
}
