#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1e5;
constexpr ll NEG = LLONG_MIN / 4;
struct Line{
    ll a, b;
    ll operator()(ll x) const{
        return a*x+b;
    }
};
struct LiChao{
    int L,  R;
    vector<Line> t;
    LiChao(int L, int R)
    : L(L), R(R), t(4*(R-L+1), Line{0, NEG})
    {}
    void add(int v, int tl, int tr, Line nw){
        int tm = tl + (tr-tl) / 2;
        int lef = nw(tl) > t[v](tl);
        int mid = nw(tm) > t[v](tm);
        if(mid) swap(t[v], nw);
        if(tl == tr) return;
        if(lef != mid) add(2*v, tl, tm, nw);
        else add(2*v+1, tm+1, tr, nw);
    }
    void add_seg(int v, int tl, int tr, int ql, int qr, Line nw){
        if(tl > qr || ql > tr) return;
        if(ql <= tl && tr <= qr){
            add(v, tl, tr, nw);
            return;
        }
        int tm = tl + (tr-tl)/2;
        add_seg(2*v, tl, tm, ql, qr, nw);
        add_seg(2*v+1, tm+1, tr, ql, qr, nw);
    }
    void add_segment(ll a, ll b, int l, int r){
        add_seg(1, L, R, l, r, {a, b});
    }
    ll query(int v, int tl, int tr, ll x){
        ll res = t[v](x);
        if (tl == tr) return res;
        int tm = tl + (tr-tl) / 2;
        if(x<=tm) return max(res, query(2*v, tl, tm, x));
        return max(res, query(2*v+1, tm+1, tr, x));
    }
    void query(ll x){
        ll res = query(1, L, R, x);
        if(res == NEG){
            cout << "NO\n";
        }else{
            cout << res << '\n';
        }
    }
};
int n;
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    int t;
    ll a, b, l, r;
    LiChao tree(0, N);
    while(n--){
        cin>>t>>a;
        if(t==1){
            cin>>b>>l>>r;
            tree.add_segment(a, b, l, r);
        }else{
            tree.query(a);
        }
    }
}
