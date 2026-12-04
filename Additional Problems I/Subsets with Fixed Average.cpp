#include<bits/stdc++.h>

using namespace std;

typedef long long ll;
typedef vector<ll> vll;
typedef vector<int> vi;

#define sz(z)(int)z.size()
#define pb push_back

const int MOD = 1e9+7;

int a[500];
int n, avg;

int max_pos = 0, max_neg = 0;
vi pos, neg;
int tot, zeros = 0;

inline vll fill_dp(vi &nums){
    vll dp(tot + 1, 0);
    dp[0] = 1;
    for(int x : nums){
        for(int j = tot; j >= x; j--){
            dp[j] += dp[j-x];
            if(dp[j] >= MOD) dp[j] -= MOD;
        }
    }
    return dp;
}

void solve(){
    tot = min(max_pos, max_neg);
    vll dp_pos = fill_dp(pos);
    vll dp_neg = fill_dp(neg);
    ll ways = 0;
    for(int sum=0; sum<= tot; sum++){
        ways += dp_pos[sum] * dp_neg[sum] % MOD;
        if(ways >= MOD) ways -= MOD;
    }
    for(int i=1; i<= zeros; i++){
        ways *= 2;
        if(ways >= MOD) ways -= MOD;
    }
    ll res = ways - 1 + MOD;
    if(res >= MOD) res -= MOD;
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n>>avg;
    for(int i=0; i<n; i++){
        cin>>a[i];
        int d = a[i] - avg;
        if(d == 0){
            zeros++;
        }else if(d > 0){
            pos.pb(d);
            max_pos += d;
        }else if(d<0){
            neg.pb(-d);
            max_neg += -d;
        }
    }
    solve();
}
