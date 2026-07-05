#include<bits/stdc++.h>
#define mem(a, v) memset(a, v, sizeof(a))

using namespace std;

const int maxn = 5000, mod = 998244353;

int t, n, res;
vector<int> edge[maxn + 10];
int fac[maxn + 10], ifac[maxn + 10], siz[maxn + 10], f[maxn + 10][maxn + 10], pre[maxn + 10][maxn + 10], suf[maxn + 10][maxn + 10], sump[maxn + 10], sums[maxn + 10], tmp[maxn + 10];

inline long long ksm(long long a, long long b){
    long long res = 1;
    for (;b; b & 1 && (res = res * a % mod), a = a * a % mod, b >>= 1);
    return res;
}

inline long long inv(long long x){
    return ksm(x, mod - 2);
}

inline void dfs(int u, int fa){
    siz[u] = 1;
    if (u != 1 && edge[u].size() == 1){
        return f[u][1] = 1, void();
    }
    for (auto v: edge[u]){
        v != fa && (dfs(v, u), siz[u] += siz[v]);
    }
    for (int i = 1; i <= n; i++){
        pre[0][i] = suf[edge[u].size() + 1][i] = 0;
    }
    pre[0][0] = suf[edge[u].size() + 1][0] = 1, sump[0] = sums[edge[u].size() + 1] = 0;
    for (int i = 1; i <= edge[u].size(); i++){
        const int v = edge[u][i - 1];
        if (v == fa){
            sump[i] = sump[i - 1];
            for (int j = 0; j <= sump[i]; j++){
                pre[i][j] = pre[i - 1][j];
            }
        }else{
            sump[i] = sump[i - 1] + siz[v];
            for (int j = 0; j <= sump[i]; j++){
                pre[i][j] = 0;
            }
            for (int j = 0; j <= sump[i - 1]; j++){
                for (int k = 1; k <= siz[v]; k++){
                    pre[i][j + k] = (pre[i][j + k] + (long long)pre[i - 1][j] * f[v][k] % mod) % mod;
                }
            }
        }
    }
    for (int i = edge[u].size(); i; i--){
        const int v = edge[u][i - 1];
        if (v == fa){
            sums[i] = sums[i + 1];
            for (int j = 0; j <= sums[i]; j++){
                suf[i][j] = suf[i + 1][j];
            }
        }else{
            sums[i] = sums[i + 1] + siz[v];
            for (int j = 0; j <= sums[i]; j++){
                suf[i][j] = 0;
            }
            for (int j = 0; j <= sums[i + 1]; j++){
                for (int k = 1; k <= siz[v]; k++){
                    suf[i][j + k] = (suf[i][j + k] + (long long)suf[i + 1][j] * f[v][k] % mod) % mod;
                }
            }
        }
    }
    for (int i = 1; i <= siz[u]; i++){
        f[u][i] = 0;
    }
    for (int i = 1; i <= edge[u].size(); i++){
        const int v = edge[u][i - 1];
        if (v != fa){
            for (int j = 0; j <= sump[i - 1] + sums[i + 1]; j++){
                tmp[j] = 0;
            }
            for (int x = 0; x <= sump[i - 1]; x++){
                for (int y = 0; y <= sums[i + 1]; y++){
                    tmp[x + y] = (tmp[x + y] + (long long)pre[i - 1][x] * suf[i + 1][y] % mod) % mod;
                }
            }
            for (int j = 1; j <= siz[v]; j++){
                for (int k = 0; k <= sump[i - 1] + sums[i + 1]; k++){
                    const long long val = (long long)f[v][j] * tmp[k] % mod * j % mod * ifac[j + k] % mod * fac[j + k - 1] % mod;
                    f[u][j + 1] = (f[u][j + 1] + val) % mod, res = (res + val * (siz[u] - siz[v] - 1) % mod) % mod;
                }
            }
        }
    }
}

int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    fac[0] = 1;
    for (int i = 1; i <= maxn; i++){
        fac[i] = (long long)fac[i - 1] * i % mod;
    }
    ifac[maxn] = inv(fac[maxn]);
    for (int i = maxn - 1; ~i; i--){
        ifac[i] = (long long)ifac[i + 1] * (i + 1) % mod;
    }
    scanf("%*d %d", &t);
    while (t--){
        scanf("%d", &n), res = 0;
        for (int i = 1; i <= n; edge[i++].clear());
        for (int i = 1; i < n; i++){
            int u, v;
            scanf("%d %d", &u, &v), edge[u].push_back(v), edge[v].push_back(u);
        }
        dfs(1, 0), printf("%d\n", res);
    }

return 0;
}