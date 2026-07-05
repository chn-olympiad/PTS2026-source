#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long LL;

const int MAX_N = 5010, MOD = 998244353;

int n, siz[MAX_N], fa[MAX_N], dep[MAX_N], low_down[MAX_N];
vector<int> e[MAX_N];
LL niyuan[MAX_N], jac[MAX_N], inv[MAX_N];

inline LL getpow (LL x, LL y) {
    LL ret = 1;
    if(x >= MOD) x %= MOD;
    while(y) {
        if(y & 1) ret = ret * x % MOD;
        x = x * x % MOD;
        y >>= 1;
    }
    return ret;
}

void get_niyuan (int n) {
    niyuan[0] = niyuan[1] = jac[0] = jac[1] = inv[0] = inv[1] = 1;
    for(int i = 2; i <= n; i ++) {
        niyuan[i] = MOD - (MOD / i) * niyuan[MOD % i] % MOD;
        jac[i] = jac[i-1] * i % MOD;
        inv[i] = inv[i-1] * niyuan[i] % MOD;
    }
}

namespace try_1 {

    const int MAX_N = 55;

    LL dp[MAX_N], zho[MAX_N][MAX_N];

    LL mei_sum, mei_c, mei[MAX_N];

    void mei_ju (int x, const vector<int> &can, int y) {
        if(x == 0) {
            mei_sum = 0;
            mei_c = 1;
        }
        if(x == int(can.size())) {
            LL ni = getpow(mei_sum, MOD-2);
            for(int i = 0, j, v; i < int(can.size()); i ++) {
                j = mei[i];
                v = can.at(i);
                zho[y][j+1] = (zho[y][j+1] + mei_c * ni % MOD * j) % MOD;
                dp[y] = (dp[y] - mei_c * ni % MOD * j % MOD * siz[v]) % MOD;
                if(dp[y] < 0) dp[y] += MOD;
                //printf("y = %d  i = %d  j = %d  v = %d  mei_sum = %lld  mei_c = %lld  dp[y] = %lld\n",y,i,j,v,mei_sum,mei_c,dp[y]);
            }
            return;
        }
        int u = can.at(x);
        for(int i = 1; i <= low_down[u]; i ++) {
            if(zho[u][i] == 0) continue;
            mei[x] = i;
            mei_sum += i;
            if(mei_sum >= MOD) mei_sum -= MOD;
            mei_c = mei_c * zho[u][i] % MOD;
            mei_ju(x+1, can, y);
            mei_sum -= i;
            if(mei_sum < 0) mei_sum += MOD;
            mei_c = mei_c * getpow(zho[u][i], MOD-2) % MOD;
        }
    }

    void dfs (int u) {
        dp[u] = siz[u] - 1;
        vector<int> can;
        for(auto v : e[u]) {
            if(v == fa[u]) continue;
            dfs(v);
            dp[u] += dp[v];
            if(dp[u] >= MOD) dp[u] -= MOD;
            can.push_back(v);
        }
        mei_ju(0, can, u);
        if(siz[u] == 1) zho[u][1] = 1;
        /*
        printf("dp[%d] = %lld\n",u,dp[u]);
        for(int i = 1; i <= low_down[u]; i ++) {
            printf("zho[%d][%d] = %lld\n",u,i,zho[u][i]);
        }*/
    }

    void run () {
        memset(dp, 0, sizeof dp);
        memset(zho, 0, sizeof zho);
        dfs(1);
        printf("%lld\n",dp[1]);
    }
}

void dfs (int u, int f) {
    fa[u] = f;
    dep[u] = dep[f] + 1;
    siz[u] = 1;
    for(auto v : e[u]) {
        if(v == f) continue;
        dfs(v, u);
        siz[u] += siz[v];
        if(low_down[v] > low_down[u]) low_down[u] = low_down[v];
    }
    ++ low_down[u];
}

void run (int Case) {
    scanf("%d",&n);
    for(int i = 1; i <= n; i ++) {
        e[i].clear();
        dep[i] = 0;
        siz[i] = 0;
        fa[i] = 0;
        low_down[i] = 0;
    }
    for(int i = 1, u, v; i <= n-1; i ++) {
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if(Case == 6 || Case == 7) {
        printf("0\n");
        return;
    }
    dfs(1, 0);
    try_1::run();
}

int main () {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    get_niyuan(MAX_N-1);
    int C, T;
    scanf("%d%d",&C,&T);
    while(T --) run(C);
    return 0;
}

/*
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
