#include <bits/stdc++.h>

using namespace std;

const int kMaxN = 5005, kMaxV = 1e5 + 5, kM = 998244353;

int c, T, n, dep[kMaxN], mxd[kMaxN], sum[kMaxN], inv[kMaxV], l[kMaxN], r[kMaxN], leaf[kMaxN], tot, cnt[kMaxN], ans[kMaxN];
vector<int> t[kMaxN], son[kMaxN], f[kMaxN];

void Init() {
    inv[1] = 1;
    for (int i = 2; i < kMaxV; i++) {
        inv[i] = 1LL * (kM - kM / i) * inv[kM % i] % kM;
    }
}

void Dfs(int u, int fa) {
    l[u] = 1e9, r[u] = -1e9, mxd[u] = dep[u], sum[u] = 0;
    son[u].push_back(0);
    for (int v : t[u]) {
        if (v != fa) {
            dep[v] = dep[u] + 1;
            cnt[u]++;
            Dfs(v, u);
            mxd[u] = max(mxd[u], mxd[v]);
            sum[u] += mxd[v] - dep[u];
            l[u] = min(l[u], l[v]);
            r[u] = max(r[u], r[v]);
            son[u].push_back(v);
        }
    }
    son[u].push_back(0);
    if (cnt[u] == 0) {
        leaf[++tot] = u, l[u] = r[u] = tot;
        f[u].resize(1);
    } else {
        f[u].resize(r[u] - l[u] + 1);
    }
}

void Dfs2(int u) {
    if (!cnt[u]) {
        f[u][0] = 1;
        return;
    }
    vector<vector<int>> g(cnt[u] + 2);
    vector<vector<int>> h(cnt[u] + 2);
    vector<int> sg(cnt[u] + 2);
    vector<int> sh(cnt[u] + 2);
    g[0].resize(1), g[0][0] = 1;
    for (int i = 1, v; i <= cnt[u]; i++) {
        Dfs2(v = son[u][i]);
        sg[i] = sg[i - 1] + mxd[v] - dep[u];
        g[i].resize(sg[i] + 1);
        for (int j = 0, x; j <= r[v] - l[v]; j++) {
            x = dep[leaf[j + l[v]]] - dep[u];
            for (int k = 0; k <= sg[i - 1]; k++) {
                g[i][k + x] = (g[i][k + x] + 1LL * g[i - 1][k] * f[v][j]) % kM;
            }
        }
    }
    h[cnt[u] + 1].resize(1), h[cnt[u] + 1][0] = 1;
    for (int i = cnt[u], v; i; i--) {
        v = son[u][i];
        sh[i] = sh[i + 1] + mxd[v] - dep[u];
        h[i].resize(sh[i] + 1);
        for (int j = 0, x; j <= r[v] - l[v]; j++) {
            x = dep[leaf[j + l[v]]] - dep[u];
            for (int k = 0; k <= sh[i + 1]; k++) {
                h[i][k + x] = (h[i][k + x] + 1LL * h[i + 1][k] * f[v][j]) % kM;
            }
        }
    }
    vector<int> mul(sum[u] + 1);
    int sumleaf = 0;
    for (int i = 1, v; i <= cnt[u]; i++) {
        v = son[u][i];
        for (int j = 0; j <= sg[i - 1]; j++) {
            for (int k = 0; k <= sh[i + 1]; k++) {
                mul[j + k] = (mul[j + k] + 1LL * g[i - 1][j] * h[i + 1][k]) % kM;
            }
        }
        for (int j = 0, x; j <= r[v] - l[v]; j++) {
            x = dep[leaf[j + l[v]]] - dep[u];
            for (int k = 0; k <= sg[i - 1] + sh[i + 1]; k++) {
                f[u][sumleaf + j] = (f[u][sumleaf + j] + 1LL * mul[k] % kM * f[v][j] % kM * x % kM * inv[k + x]) % kM;
            }
        }
        sumleaf += r[v] - l[v] + 1;
        for (int j = 0; j <= sum[u]; j++) {
            mul[j] = 0;
        }
    }
}

void Dfs3(int u) {
    int sumleaf = 0, sum = 0;
    for (int i = 1, v; i <= cnt[u]; i++) {
        ans[v = son[u][i]] = (ans[u] + 1) % kM;
        for (int j = 0; j <= r[v] - l[v]; j++) {
            ans[v] = (ans[v] - f[u][sumleaf + j] + kM) % kM;
        }
        sumleaf += r[v] - l[v] + 1;
        Dfs3(v);
    }
}

void Clear() {
    tot = 0;
    for (int i = 1; i <= n; i++) {
        t[i].clear(), son[i].clear(), f[i].clear();
        cnt[i] = ans[i] = 0;
    }
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    // freopen("//home//noilinux//day1//recollector//recollector7.in", "r", stdin);
    ios::sync_with_stdio(0), cin.tie(0);
    for (cin >> c >> T, Init(); T; T--, Clear()) {
        cin >> n;
        for (int i = 1, u, v; i < n; i++) {
            cin >> u >> v;
            t[u].push_back(v), t[v].push_back(u);
        }
        Dfs(1, 0);
        Dfs2(1);
        Dfs3(1);
        int aans = 0;
        for (int i = 1; i <= n; i++) {
            aans = (aans + ans[i]) % kM;
        }
        cout << aans << '\n';
    }
	return 0;
}

// ulimit -s 102400 && g++ -std=c++14 -O2 -static -o recollector recollector.cpp && time ./recollector