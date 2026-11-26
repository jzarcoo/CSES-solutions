#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 2e5;

int n;
int a[N];

inline int fact_pow(int n){
    int res = 0;
    while(n){
        n >>= 1;
        res += n;
    }
    return res;
}

void solve(){
    vector<int> xs(n+1);
    for(int i=0; i<=n; i++){
        xs[i] = fact_pow(i);
    }
    int r = 0;
    for(int i=0; i<n; i++){
        int odd = xs[n-1] - xs[i] - xs[n-1-i];
        if(odd == 0){
            r ^= a[i];
        }
    }
    cout << r << '\n';
}

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    int r=0;
    for(int i=0, m = n-1; i<n; i++) {
        cin>>a[i];
        if((i & m) == i){
            r^=a[i];
        }
    }
    cout << r << '\n';
    //solve();
}
