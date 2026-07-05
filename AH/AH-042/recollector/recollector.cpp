#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
constexpr int N = 5005, MOD = 998244353;
int inv[N];
std::vector<int> graph[N];
using ULL = unsigned long long;
inline int qpow(int b, int n) {
    int res = 1;
    while (n) {
        if (n & 1) res = (ULL)res * b % MOD;
        b = (ULL)b * b % MOD, n >>= 1;
    }
    return res;
}
inline void add(int &x, int y) { if ((x += y) >= MOD) x -= MOD; }
inline void sub(int &x, int y) { if ((x -= y) < 0) x += MOD; }
struct BF1 {
    constexpr static int N = 25;
    unsigned isHeavy;
    int chs[N]{}, cnt[N]{};
    bool check(int u, int fa) {
        int heavyCnt = 0;
        for (int v : graph[u]) {
            if (v == fa) continue;
            if (isHeavy >> v-1 & 1) cnt[v] = cnt[u], heavyCnt++, chs[u] = v;
            else cnt[v] = cnt[u] + 1;
            if (!check(v, u))
                return false;
        }
        return heavyCnt == 1 || !(graph[u].size() - bool(fa));
    }
    int ans;
    std::pair<int,int> dfs(int u, int fa) {
        int ret = 1, lensum = 0, prob = 1;
        std::vector<int> len(graph[u].size()); int idx=0;
        for (int v : graph[u]) {
            if (v == fa) continue;
            auto tmp = dfs(v, u);
            len[idx] = tmp.first;
            prob = (ULL)tmp.second * prob % MOD;
            lensum += len[idx];
            if (v == chs[u]) ret += len[idx];
            ++idx;
        }
        int invv = inv[lensum];
        idx = 0;
        for (int v : graph[u]) {
            if (v == fa) continue;
            if (v == chs[u]) prob = (ULL)prob * invv % MOD * len[idx] % MOD;
            ++idx;
        }
        return {ret, prob};
    }
    inline void operator()(int n) {
        ans = 0;
        for (isHeavy = 0; !(isHeavy >> n); isHeavy += 2) {
            if (check(1, 0)) {
                int curProb = dfs(1, 0).second, sum = 0;
                for (int i = 1; i <= n; i++)
                    sum += cnt[i];
                add(ans, (ULL)curProb * sum % MOD);
                // printf("%d %d\n", isHeavy, ans);
                // for (int i = 1; i <= n; i++)
                //     printf("%d: hson=%d, cnt=%d\n", i, chs[i], cnt[i]);
            }
        }
        printf("%d\n", ans);
    }
};
struct BF2 {
    constexpr static int N = 55;
    int n;
    int f[N][N][N]{}; // 当前节点，轻边数量，当前重链高度
    int g[N][N][N]{}; // cnt, sum_lightchain_height, current_lightchain_height
    void dfs1(int u, int fa) {
        if (graph[u].size() == 1 && fa) {
            for (int cnt = 0; cnt <= n; cnt++)
                f[u][cnt][1] = 1;
        }
        for (int v : graph[u]) {
            if (v == fa) continue;
            dfs1(v, u);
        }
        for (int ov : graph[u]) {
            if (ov == fa) continue;
            for (int vlen = 1; vlen <= n; vlen++) {
                for (int cnt = 0; cnt <= n; cnt++) {
                    if (!f[ov][cnt][vlen]) continue;
                    for (int sumh = vlen; sumh <= n; sumh++)
                        add(f[u][cnt][vlen+1], (ULL)f[ov][cnt][vlen] * inv[sumh] % MOD * vlen % MOD);
                }
            }
        }
    }
    void dfs2(int u, int fa) {
        for (int v : graph[u]) {
            if (v == fa) continue;
            for (int cnt = 1; cnt <= n; cnt++)
                for (int ulen = 1; ulen <= n; ulen++) {
                    add(g[v][cnt][ulen], g[u][cnt][ulen]);
                    for (int vlen = 1; vlen <= n; vlen++)
                        add(g[v][cnt+1][vlen], g[u][cnt][ulen]);
                }
            dfs2(v, u);
        }
    }
    inline void operator()(int n_) {
        n = n_;
        dfs1(1, 0);
        for (int cnt = 1; cnt <= n; cnt++)
            for (int ulen = 1; ulen <= n; ulen++)
                g[1][cnt][ulen] = f[1][cnt][ulen];
        dfs2(1, 0);
        
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            for (int cnt = 0; cnt <= n; cnt++) {
                int sum = 0;
                for (int ulen = 1; ulen <= n; ulen++)
                    add(sum, f[i][cnt][ulen]),
                    sub(sum, g[i][cnt][ulen]);
                add(ans, (ULL)cnt * sum % MOD);
            }
        }
        printf("%d\n", ans);
    }
};
int main() {
    inv[1] = 1;
    for (int i = 2; i <= 5000; i++)
        inv[i] = (ULL)(MOD - MOD / i) * inv[MOD % i] % MOD;

    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int TestId, TestCnt, n;
    scanf("%d%d", &TestId, &TestCnt);
    while (TestCnt--) {
        scanf("%d", &n);
        for (int i = 1; i <= n; i++) graph[i].clear();
        for (int i = 1, u, v; i < n; i++) {
            scanf("%d%d", &u, &v);
            graph[u].push_back(v);
            graph[v].push_back(u);
        }
        switch (TestId) {
        case 6: case 7:         { puts("0"); break; }
        case 1: case 2:         { BF1 sol; sol(n); break; }
        case 3: case 4: case 5: { BF1 sol; sol(n); break; }
        }
    }
    return 0;
}