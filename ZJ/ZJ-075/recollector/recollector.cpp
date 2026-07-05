#include <iostream>
#include <vector>
#include <cstring>
using namespace std;
const int maxn = 5005, mod = 998244353;
int qpow(int x, int y) {
    int res = 1;
    while (y) {
        if (y & 1) res = 1ll * res * x % mod;
        x = 1ll * x * x % mod; y >>= 1;
    }
    return res;
}
int c, T, ans;
int n, inv[maxn];
vector<int> vec[maxn];
int siz[maxn], s[maxn][maxn], dp[maxn], dp2[maxn][maxn], dp3[maxn];
void dfs(int x, int fa) {
    siz[x] = 1;
    for (int i = 0; i < vec[x].size(); i++) {
        int v = vec[x][i];
        if (v == fa) continue;
        dfs(v, x);
    }
    dp[0] = 1; dp2[vec[x].size()][0] = 1;
    for (int i = vec[x].size() - 1; i >= 0; i--) {
        int v = vec[x][i];
        if (v == fa) {
            for (int j = 0; j <= siz[x]; j++) dp2[i][j] = dp2[i + 1][j];
            continue;
        }
        for (int j = siz[x] - 1; j >= 0; j--) {
            for (int k = siz[v]; k >= 1; k--) {
                dp2[i][j + k] = (dp2[i][j + k] + 1ll * dp2[i + 1][j] * s[v][k] % mod) % mod;
            }
        }
        siz[x] += siz[v];
    }
    if (siz[x] == 1) {
        dp[0] = dp2[vec[x].size()][0] = 0;
        s[x][1] = 1;
        return ;
    }
    int Siz = siz[x];
    siz[x] = 1;
    for (int i = 0; i < vec[x].size(); i++) {
        int v = vec[x][i];
        if (v == fa) continue;
        for (int j = 0; j <= Siz; j++) dp3[j] = 0;
        for (int j = 0; j <= siz[x]; j++) {
            if (!dp[j]) continue;
            for (int k = 0; k <= Siz - siz[x] - siz[v]; k++) {
                dp3[j + k] = (dp3[j + k] + 1ll * dp[j] * dp2[i + 1][k] % mod) % mod;
            }
        }
        int ss = 0;
        for (int j = 1; j <= siz[v]; j++) {
            if (!s[v][j]) continue;
            int sum = 0;
            for (int k = 0; k <= Siz - siz[v]; k++) {
                sum = (sum + 1ll * s[v][j] * dp3[k] % mod * j % mod * inv[j + k] % mod) % mod;
            }
            ss = (ss + sum) % mod;
            s[x][j + 1] = (s[x][j + 1] + sum) % mod;
        }
        ans = (ans + 1ll * (1 + mod - ss) * siz[v] % mod) % mod;
        for (int j = siz[x]; j >= 0; j--) {
            for (int k = siz[v]; k >= 1; k--) {
                dp[j + k] = (dp[j + k] + 1ll * dp[j] * s[v][k] % mod) % mod;
            }
            dp[j] = 0;
        }
        siz[x] += siz[v];
    }

    siz[x] = 1; dp2[vec[x].size()][0] = 0;
    for (int i = vec[x].size() - 1; i >= 0; i--) {
        int v = vec[x][i];
        if (v == fa) {
            for (int j = 0; j <= siz[x]; j++) dp2[i][j] = 0;
            continue;
        }
        for (int j = siz[x] + siz[v]; j >= 0; j--) {
            dp2[i][j] = 0;
        }
        siz[x] += siz[v];
    }
    for (int i = 0; i <= n; i++) dp[i] = 0;
}
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    scanf("%d%d", &c, &T);
    for (int i = 1; i <= 5000; i++) {
        inv[i] = qpow(i, mod - 2);
    }
    while (T--) {
        scanf("%d", &n);
        for (int i = 1; i < n; i++) {
            int u, v;
            scanf("%d%d", &u, &v);
            vec[u].push_back(v);
            vec[v].push_back(u);
        }
        dfs(1, 0);
        printf("%d\n", ans);
        ans = 0;
        for (int i = 1; i <= n; i++) {
            vec[i].clear();
            for (int j = 1; j <= n; j++) s[i][j] = 0;
        }
    }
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
