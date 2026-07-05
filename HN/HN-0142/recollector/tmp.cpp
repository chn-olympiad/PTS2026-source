#include <bits/stdc++.h>

using namespace std;

const int kMaxN = 5005, kM = 998244353;

int c, T, n, dep[kMaxN], siz[kMaxN], inv[kMaxN], l[kMaxN], r[kMaxN], leaf[kMaxN], tot;
long long ans;
bool isl[kMaxN];
vector<int> t[kMaxN], f[kMaxN];

void Init() {
    inv[1] = 1;
    for (int i = 2; i < kMaxN; i++) {
        inv[i] = 1LL * (kM - kM / i) * inv[kM % i] % kM;
    }
}

void Dfs(int u, int fa) {
    int cnt = 0, maxs = 0;
    siz[u] = 1, l[u] = 1e9, r[u] = -1e9;
    for (int v : t[u]) {
        if (v != fa) {
            dep[v] = dep[u] + 1;
            cnt++;
            Dfs(v, u);
            // ans += 1LL * siz[u] * siz[v];
            siz[u] += siz[v];
            l[u] = min(l[u], l[v]);
            r[u] = max(r[u], r[v]);
        }
    }
    int sum = 0;
    for (int v : t[u]) {
        if (v != fa) {
            ans += 1LL * sum * (siz[u] - sum - siz[v]);
            sum += siz[v];
        }
    }
    ans += 1LL * cnt * siz[u];
    if (cnt == 0) {
        isl[u] = 1, leaf[++tot] = u, l[u] = r[u] = tot;
    } else {
        f[u].resize(r[u] - l[u] + 1);
    }
}

void Dfs2(int u, int fa) {
    if (isl[u]) {
        f[u][0] = 1;
        return;
    }
    vector<int> g(siz[u] + 1), h(siz[u] + 1);
    for (int v : t[u]) {
        if (v != fa) {
            Dfs2(v, u);
            for (int i = 0, x; i <= r[u] - l[u]; i++) {
                x = dep[leaf[i + l[u]]] - dep[u] + 1;
                for (int j = 0; j + x <= siz[u]; j++) {
                    h[j + x] = (h[j + x] + 1LL * h[j] * f[v][i]) % kM;
                }
            }
            for (int i = 0; i <= siz[u]; i++) {
                g[i] = h[i], h[i] = 0;
            }
        }
    }
    for (int v : t[u]) {
        if (v != fa) {

        }
    }
}

void Clear() {
    tot = 0;
    for (int i = 1; i <= n; i++) {
        t[i].clear(), f[i].clear();
        isl[i] = 0;
    }
}

int main() {
    // freopen("recollector.in", "r", stdin);
    // freopen("recollector.out", "w", stdout);
    freopen("//home//noilinux//day1//recollector//recollector7.in", "r", stdin);
    ios::sync_with_stdio(0), cin.tie(0);
    for (cin >> c >> T, Init(); T; T--, Clear()) {
        cin >> n;
        for (int i = 1, u, v; i < n; i++) {
            cin >> u >> v;
            t[u].push_back(v),t[v].push_back(u);
        }
        Dfs(1, 0);
        cout << ans << '\n';
    }
    cerr << 35324582 * 4 / 1024. / 1024. << "MB";
	return 0;
}

// ulimit -s 102400 && g++ -std=c++14 -O2 -static -o tmp tmp.cpp && time ./tmp