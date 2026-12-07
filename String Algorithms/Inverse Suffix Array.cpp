#include<bits/stdc++.h>
using namespace std;
const int N = 1e5;
int sa[N], order[N+1];
int n;
void fail(){
    cout << -1 << '\n';
    exit(0);
}
void solve(){
    string s(n, 'a');
    char ch = 'a';
    for(int i=1; i<n; i++){
        if(order[sa[i-1]] > order[sa[i]]){
            ch++;
            if(ch > 'z') fail();
        }
        s[sa[i] - 1] = ch;
    }
    cout << s << '\n';
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    for(int i=0, x; i<n; i++){
        cin>>x;
        sa[i] = x;
        order[x - 1] = i + 1;
    }
    solve();
}
