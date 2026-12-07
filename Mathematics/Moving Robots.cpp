#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

const int N = 8;
const int S = 64;
const int D = 4;
const int dr[]{1,0,-1,0};
const int dc[]{0,-1,0,1};

using Mat = array<array<ld, S>, S>;

int k;

inline bool inside(int r, int c){
    return 0<=r && r < N && 0<=c && c<N;
}

Mat mult(const Mat &a, const Mat &b){
    Mat c{};
    for(int i=0; i<S; i++){
        for(int j=0; j<S; j++){
            for(int k=0; k<S; k++){
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    return c;
}

Mat binpow(Mat M, int k){
    Mat res{};
    for(int i=0; i<S; i++) res[i][i] = 1.0;
    while(k){
        if(k&1) res = mult(res, M);
        M = mult(M, M);
        k >>= 1;
    }
    return res;
}

Mat build(){
    Mat M{};
    for(int r=0; r<N;r++){
        for(int c=0; c<N;c++){
            int cur = N*r + c;
            int deg = 0;
            for(int d=0; d<D; d++){
                int nr = r + dr[d], nc = c + dc[d];
                if(inside(nr, nc)) {
                    deg++;
                }
            }
            for(int d=0; d<D; d++){
                int nr = r + dr[d], nc = c + dc[d];
                if(inside(nr, nc)) {
                    int nxt = N * nr + nc;
                    M[cur][nxt] = 1.0 / deg;
                }
            }
        }
    }
    return M;
}

void solve(){
    Mat M = build();
    Mat MK = binpow(M, k);
    ld ans = 0.0;
    for(int cur = 0; cur < S; cur++){
        ld p_empty = 1.0;
        for(int from = 0; from < S; from++){
            p_empty *= (1.0 - MK[from][cur]);
        }
        ans += p_empty;
    }
    cout << fixed << setprecision(6) << ans << '\n';
}

int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>k;
    solve();
}
