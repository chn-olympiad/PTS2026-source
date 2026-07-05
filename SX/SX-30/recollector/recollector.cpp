#include <bits/stdc++.h>
using namespace std;

const int T = 5, N = 5e3, MOD = 998244353;

vector<int> graph[N + 5];

int quickpow(int a, int b) {
    int sum = 1;
    while (b) {
        if (b & 1)
            sum = 1ll * sum * a % MOD;
        a = 1ll * a * a % MOD;
        b >>= 1;
    }
    return sum;
}

int g[N + 5], p[N + 5], dep[N + 5], f[N + 5][N + 5], ans;

void dfs1(int cur, int fa) {
    dep[cur] = dep[fa] + 1;
    int sum = 0;
    for (int to : graph[cur]) {
        if (to == fa)
            continue;
        dfs1(to, cur);
        g[cur] = max(g[cur], g[to]);
        sum += g[to];
    }
    g[cur]++;
    for (int to : graph[cur]) {
        if (to == fa)
            continue;
        p[to] = 1ll * g[to] * quickpow(sum, MOD - 2) % MOD;
    }
}

void dfs2(int cur, int fa) {
	int sum = 0;
    for (int i = 0; i <= dep[cur]; i++) {
        ans = (ans + 1ll * i * f[cur][i]) % MOD;
        sum = (sum + 1ll * i * f[cur][i]) % MOD;
	}
    for (int to : graph[cur]) {
        if (to == fa)
            continue;
        for (int i = 0; i <= dep[cur]; i++) {
            f[to][i] = (f[to][i] + 1ll * f[cur][i] * p[to] % MOD) % MOD;
            f[to][i + 1] = (f[to][i + 1] + 1ll * f[cur][i] * (1 - p[to] + MOD) % MOD) % MOD;
        }
        dfs2(to, cur);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, t;
    cin >> c >> t;
    while (t--) {
        for (int i = 0; i <= N; i++)
            graph[i].clear();
        memset(f, 0, sizeof(f));
        memset(p, 0, sizeof(p));
        memset(g, 0, sizeof(g));
        memset(dep, 0, sizeof(dep));
        int n;
        cin >> n;
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            graph[u].push_back(v);
            graph[v].push_back(u);
        }
        p[1] = 1;
        dfs1(1, 0);
        ans = 0;
        f[1][0] = 1;
        dfs2(1, 0);
        cout << ans << '\n';
    }
    return 0;
}
