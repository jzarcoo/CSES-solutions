#include<bits/stdc++.h>
using namespace std;

constexpr int N = 2*1e5;

vector<int> pr, lp(N+1), ans;
int n;

void criba(){
    for(int i=2; i<=N; i++){
        if(!lp[i]){
            lp[i] = i;
            pr.push_back(i);
        }
        for(int j=0; i*pr[j] <= N; j++){
            lp[i*pr[j]] = pr[j];
            if (pr[j] == lp[i]) break;
        }
    }
}

void solve(){
    criba();
    ans.resize(n+1);
    int pos = n;
    while(pos > 0){
        int prime = *lower_bound(pr.begin(), pr.end(), pos + 1);
        for (int ini = prime - pos, tmp = pos; ini <= pos; ini++){
            ans[ini] = tmp--;
        }
        pos = prime - pos - 1;
    }
    for(int i=1; i<=n; i++) cout << ans[i] << " \n"[i==n];
}

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    for(int i=1; i<=n; i++)
        cout << i << " \n"[i==n];
    solve();
}

