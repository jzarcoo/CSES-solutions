#include<bits/stdc++.h>
using namespace std;

int n, m;
vector<string> g;

struct SAT{
    int nv, n;
    vector<int> order, comp, assignment, used;
    vector<vector<int>> g, rg;
    SAT(int nv)
    : nv(nv), n(2*nv),
    comp(n, -1), assignment(n), used(n),
    g(n), rg(n)
    {
    }
    void dfs1(int v){
        used[v] = true;
        for(int to : g[v]){
            if(!used[to]){
                dfs1(to);
            }
        }
        order.push_back(v);
    }
    void dfs2(int v, int c){
        comp[v] = c;
        for(int to : rg[v]){
            if(comp[to] == -1){
                dfs2(to, c);
            }
        }
    }
    bool solve(){
        for(int i=0; i<n; i++){
            if(!used[i]){
                dfs1(i);
            }
        }
        for(int i=0, j = 0; i<n; i++){
            int v = order[n-1-i];
            if(comp[v] == -1){
                dfs2(v, j++);
            }
        }
        for(int v=0; v<n; v+=2){
            if(comp[v] == comp[v+1]){
                return false;
            }
            assignment[v/2] = comp[v] > comp[v+1];
        }
        return true;
    }
    void add(int a, bool na, int b, bool nb)
    {
        int va = 2 * a ^ na, vb = 2 * b ^ nb;
        int vna = va ^ 1, vnb = vb ^ 1;
        g[vnb].push_back(va);
        g[vna].push_back(vb);
        rg[va].push_back(vnb);
        rg[vb].push_back(vna);
    }
};

void solve(){
    SAT sat(n*m);
    vector<string> op(n*m);
    auto add = [&](int ca, int cb){
        for(int i=0; i<2; i++){
            for(int j=0; j<2; j++){
                if(op[ca][i] == op[cb][j]){
                    sat.add(ca, i, cb, j);
                }
            }
        }
    };
    for(int r=0; r<n; r++){
        for(int c=0; c<m; c++){
            int cell = r * m + c;
            if (g[r][c] == 'A') op[cell] = "BC";
            else if(g[r][c] == 'B') op[cell] = "AC";
            else op[cell] = "AB";
            if(r-1 >= 0) add(cell, cell - m);
            if(c-1 >= 0) add(cell, cell - 1);
        }
   }
   if(!sat.solve()){
       cout << "IMPOSSIBLE\n";
       return ;
   }
   for(int r=0; r<n; r++){
       for(int c=0; c<m; c++){
           int cell = r*m+c;
           cout << op[cell][sat.assignment[cell]];
       }
       cout << '\n';
   }
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m;
    g =vector<string>(n); for(string &s: g) cin>>s;
    solve();
}
