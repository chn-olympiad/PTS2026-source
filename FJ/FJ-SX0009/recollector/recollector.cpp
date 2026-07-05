#include <bits/stdc++.h>

using namespace std;
using poly = vector<int>;

const int N = 5005, P = 998244353;

int qpow(int x, int y = P - 2) {
    int res = 1;
    while (y) {
        if (y & 1) res = 1ll * res * x % P;
        x = 1ll * x * x % P;
        y >>= 1;
    }
    return res;
}

vector<int> G[N];
int n, inv[N], siz[N], res;

poly operator * (poly x, poly y) {
    poly w(x.size() + y.size() - 1);
    for (int i = 0; i < x.size(); ++i) {
        for (int j = 0; j < y.size(); ++j) {
            w[i + j] = (w[i + j] + 1ll * x[i] * y[j]) % P;
        }
    }
    return w;
}

poly operator / (poly x, poly y) {
    poly w(x.size() - y.size() + 1);
    int o = qpow(y.back());
    for (int i = w.size() - 1; ~i; --i) {
        w[i] = 1ll * x[i + y.size() - 1] * o % P;
        for (int j = y.size() - 1; ~j; --j) {
            x[i + j] = (x[i + j] - 1ll * w[i] * y[j] % P + P) % P;
        }
    }
    assert(count(x.begin(), x.end(), 0) == x.size());
    return w;
}

poly solve(vector< pair<int, poly> > w) {
    if (w.empty()) return {0, 1};
    int S = 0;
    poly mul = {1};
    for (auto x : w) S += x.first, mul = mul * x.second;
    poly ans(n + 1);
    for (int i = 0; i < w.size(); ++i) {
        poly prod;
        if (w[i].second.size() * 2 <= mul.size()) {
            prod = mul / w[i].second;
        } else {
            prod = {1};
            for (int j = 0; j < w.size(); ++j) {
                if (j != i) prod = prod * w[j].second;
            }
        }
        for (int j = 0; j < prod.size(); ++j) {
            for (int k = 0; k < w[i].second.size(); ++k) {
                int coef = 1ll * w[i].second[k] * prod[j] % P * k % P * inv[j + k] % P;
                if (!coef) continue;
                res = (res + 1ll * coef * (S - w[i].first)) % P;
                ans[k + 1] = (ans[k + 1] + coef) % P;
            }
        }
    }
    while (!ans.back()) ans.pop_back();
    return ans;
}

poly dfs(int x, int fa = 0) {
    siz[x] = 1;
    vector< pair<int, poly> > info;
    for (auto v : G[x]) {
        if (v != fa) {
            poly W = dfs(v, x);
            siz[x] += siz[v];
            info.push_back({siz[v], W});
        }
    }
    return solve(info);
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int T; scanf("%*d%d", &T);
    while (T--) {
        scanf("%d", &n);
        for (int i = 1; i <= n; ++i) G[i].clear(), inv[i] = (i == 1 ? 1 : 1ll * (P - P / i) * inv[P % i] % P);
        for (int i = 1, x, y; i < n; ++i) {
            scanf("%d%d", &x, &y);
            G[x].push_back(y);
            G[y].push_back(x);
        }
        res = 0, dfs(1), printf("%d\n", res);
    }
    return 0;
}