#include<bits/stdc++.h>
using namespace std;
typedef vector<int> vi;
#define pb push_back
#define all(z)z.begin(), z.end()
#define sz(z)(int)z.size()
#define print(v) for(auto x :v ) {cout << x << ' ';} 
int n, k;
void solve(){
    if (n > k*k) {
        cout << "IMPOSSIBLE\n";
        return;
    }
    int b = ceil((double)n / k);
    for(int i=0, last = k; i<b; i++){
        for(int j = last; j>i*k; j--){
            cout << j << ' ';
        }
        last += k;
        if(last>n) last = n;
    }
    cout << '\n';
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    int t;
    cin>>t;
    while(t--){
        cin>>n>>k;
        solve();
    }
}
