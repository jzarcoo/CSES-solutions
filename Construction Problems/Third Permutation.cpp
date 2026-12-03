#include<bits/stdc++.h>
using namespace std;
#define fo(i,n) for(int i=0; i<n; i++)
const int N = 1e5;
int n;
int a[N], b[N], c[N];
void solve(){
    if(n<=2){
        cout << "IMPOSSIBLE\n";
        return;
    }
    if(n == 3){
        fo(i, n){
            c[i] = 6 - a[i] - b[i];
        }
    }else{
        iota(c, c+n+1, 1);
        fo(i, n){
            if(c[i] == a[i] || c[i] == b[i]){
                fo(j, min(n, 4)){
                    if(c[i] != a[j] && c[i] != b[j] 
                            && c[j] != a[i] && c[j] != b[i])
                    {
                        swap(c[i], c[j]);
                        break;
                    }
                }
            }
        }
    }
    for(int i=0; i<n; i++) cout << c[i] << " \n"[i+1 == n];
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0); 
    cin>>n;
    fo(i,n) cin>>a[i];
    fo(i,n) cin>>b[i];
    solve();
}
