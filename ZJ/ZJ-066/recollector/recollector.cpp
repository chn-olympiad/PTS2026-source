#include <bits/stdc++.h>

using i64 = long long;

constexpr int N = 5005, P = 998244353;

i64 power(i64 x, i64 y) {
    i64 res = 1;
    for (; y; y /= 2, x = x * x % P) {
        if (y % 2) res = res * x % P;
    }
    return res;
}
i64 inv(i64 x) {
    return power(x, P - 2);
}

int n, siz[N];
i64 sum = 0, inver[N], sub[N];
std::vector<int> adj[N];

inline i64 norm(i64 x) {
    if (x >= P) x -= P;
    if (x < 0) x += P;
    return x;
}

std::vector<i64> dfs(int x, int p = -1) {
    siz[x] = 0;
    std::vector<std::vector<i64>> son;
    std::vector<i64> f(1);
    f[0] = 1;
    int maxlen = 0;
    for (int y : adj[x]) if (y != p) {
        son.push_back(dfs(y, x));
        siz[x] += siz[y];
        const auto &g = son.back();

        int c = f.size(), s = g.size();
        std::vector<i64> nf(c + s - 1);
        for (int i = 0; i < c; i++) {
            for (int j = 0; j < s; j++) {
                nf[i + j] += f[i] * g[j] % P;
                nf[i + j] = norm(nf[i + j]);
            }
        }
        f = std::move(nf);

        maxlen = std::max(maxlen, s - 1);
    }

    std::vector<i64> h(maxlen + 2);
    if (adj[x].size() == (p != -1)) {
        h[1] = 1;
    } else {
        for (int i = 0, j = 0; i < adj[x].size(); i++) {
            int y = adj[x][i];
            if (y == p) continue;
            const auto &g = son[j++];

            int c = f.size(), s = g.size();
            auto nf = f;
            i64 iniv = inv(g[s - 1]);
            for (int u = c - 1; u >= s - 1; u--) {
                sub[u - (s - 1)] = nf[u] * iniv % P;
                for (int v = s - 1; v >= 0; v--) {
                    nf[u - (s - 1 - v)] -= g[v] * sub[u - (s - 1)] % P;
                    nf[u - (s - 1 - v)] = norm(nf[u - (s - 1 - v)]);
                }
            }
            for (int i = 0; i <= c - s; i++) {
                for (int j = 1; j < s; j++) {
                    h[j + 1] += sub[i] * g[j] % P * j % P * inver[i + j] % P;
                    h[j + 1] = norm(h[j + 1]);
                    sum += sub[i] * g[j] % P * j % P * inver[i + j] % P * (siz[x] - siz[y]) % P;
                    sum = norm(sum);
                }
            }
        }
    }

    siz[x]++;
    return h;
}

void solve() {
    std::cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y;
        std::cin >> x >> y;
        x--, y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    dfs(0);
    std::cout << sum << "\n";

    for (int i = 0; i < n; i++) adj[i].clear();
    sum = 0;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    for (int i = 0; i < N; i++) inver[i] = inv(i);

    int c, t;
    std::cin >> c >> t;

    while (t--) solve();

    return 0;
}