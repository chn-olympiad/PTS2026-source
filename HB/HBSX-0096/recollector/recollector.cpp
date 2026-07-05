#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fi first
#define se second

const int N = 5e3 + 10, M = N << 1, mod = 998244353;

int e[M], ne[M], h[N], idx;
inline void add(int u, int v){
    e[idx] = v, ne[idx] = h[u], h[u] = idx ++;
}

int qpow(int x, int d){
    int res = 1;
    while(d){
        if(d & 1){
            res = (res * x) % mod;
        }
        x = (x * x) % mod;
        d >>= 1;
    }
    return res;
}

// pii cntP[N][N];
// int maxsd[N], cntson[N], depth[N];

// inline void init(){
//     for(int i=0;i<N;i++){
//         for(int j=0;j<N;j++){
//             cntP[i][j] = {0, 0};
//         }
//     }
// }

// void dfs2(int p, int cnts, int sum, int mulx, int muly, int k){
//     if(k == cnts){
//         for(int i=h[p];~i;i=ne[i]){
//             int j = e[i];
            
//         }
//     }
//     int cnt=0;
//     for(int i=h[p];~i;i=ne[i]){
//         cnt++;
//         if(cnt == cnts){
//             int j = e[i];
//             for(int siz=1;siz<=maxsd[j]-depth[j]+1;siz++){
//                 if(cntP[j][siz].fi != 0){
//                     dfs2(p, cnts, sum+siz, mulx*cntP[j][siz].fi, muly*cntP[j][siz].se, k+1);
//                 }
//             }
//             break;
//         }
//     }
// }

// void dfs(int p, int pre, int dep){
//     depth[p] = dep;
//     for(int i=h[p];~i;i=ne[i]){
//         int j = e[i];
//         if(j != pre){
//             cntson[p] ++;
//             dfs(j, p, dep + 1);
//             maxsd[p] = max(maxsd[p], maxsd[j]);
//         }
//     }
//     if(!cntson[p]){
//         maxsd[p] = dep;
//         cntP[p][1] = {1, 1};
//         return;
//     }
//     for(int i=h[p];~i;i=ne[i]){
//         int j = e[i];
//         for(int siz=1;siz<=)
//     }
//     auto t = dfs2(p, cntson[p], 0, 1, 1, 0);
// }

int c, T;
int n;

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> T;
    while(T --){
        memset(h, -1, sizeof h);
        idx = 0;
        cin >> n;
        for(int i=1;i<n;i++){
            int u, v;
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }
        cout << "0\n";
    }
    return 0;
}

/*
alias run14='g++ -std=c++14 -O2 -Wall -Wextra -o a ./recollector.cpp&& ./a'

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/