#include<bits/stdc++.h>
using namespace std;
const int N = 3001, K=26;
const int INF = 1e9;
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    int n, k; cin>>n>>k;
    long long ans = 0;
    array<array<int, N>, K> prev, cur;
    for(int c=0; c<k; c++){
        prev[c].fill(INF);
        cur[c][0] = INF;
    }
    for(int row=1; row<=n; row++) {
        string s; cin>>s;
        for(int col=1; col<=n; col++) {
            int letter = s[col - 1] - 'A';
            int mx = 0;
            for(int c=0; c<k; c++){
                int res = 1;
                if (letter != c) {
                    int mn = min({prev[c][col], prev[c][col-1], cur[c][col-1]});
                    res = mn + (mn != INF);
                }
                mx = max(mx, res);
                cur[c][col] = res;
            }
            int new_squares = min(row, col) - mx + 1;
            if(new_squares > 0) ans += new_squares;
        }
        prev.swap(cur);
    }
    cout << ans << '\n';
}
