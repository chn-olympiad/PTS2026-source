#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 5002;
const int mod = 998244353;

int qpow(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

int fact[MAXN], invfact[MAXN], inv[MAXN];

void init() {
    const int N = 5000;
    fact[0] = invfact[0] = 1;
    for (int i = 1; i <= N; ++i) {
        fact[i] = fact[i - 1] * i % mod;
    }
    invfact[N] = qpow(fact[N], mod - 2);
    for (int i = N - 1; i >= 1; --i) {
        invfact[i] = invfact[i + 1] * (i + 1) % mod;
    }
    for (int i = 1; i <= N; ++i) {
        inv[i] = invfact[i] * fact[i - 1] % mod;
    }
}

struct Node {
    int p, to, len;

    Node() { p = to = len = 0; }
    Node(int p_, int to_, int len_) {
        p = p_, to = to_, len = len_;
    }
};

int p[MAXN], ldp[MAXN][MAXN], rdp[MAXN][MAXN], n, siz[MAXN], mp[MAXN], lMax[MAXN], rMax[MAXN];
vector<int> tree[MAXN];
vector<Node> node[MAXN];

void dfs(int u, int fa) {
    siz[u] = 1;
    vector<int> sons;
    for (int v : tree[u]) {
        if (v == fa) continue;
        dfs(v, u);
        siz[u] += siz[v];
        sons.push_back(v);
    }

    if (sons.empty()) {
        node[u].push_back(Node(1, u, 1));
        return;
    }

    ldp[0][0] = 1;
    lMax[0] = 0;
    int cnt = 0;
    for (int v : sons) {
        ++cnt;
        mp[v] = cnt;
        int sum = 0;
        int add = 0;
        for (Node x : node[v]) add = max(add, x.len);
        lMax[cnt] = lMax[cnt - 1] + add;
        for (Node x : node[v]) {
            for (int i = x.len; i <= x.len + lMax[cnt - 1]; ++i) {
                ldp[cnt][i] = (ldp[cnt][i] + ldp[cnt - 1][i - x.len] * x.p % mod) % mod;
            }
        }
    }

    rdp[cnt + 1][0] = 1;
    rMax[cnt + 1] = 0;
    for (int j = sons.size() - 1; j >= 0; --j) {
        int v = sons[j];
        int add = 0;
        for (Node x : node[v]) add = max(add, x.len);
        rMax[mp[v]] = rMax[mp[v] + 1] + add;
        for (Node x : node[v]) {
            for (int i = x.len; i <= x.len + rMax[mp[v] + 1]; ++i) {
                rdp[mp[v]][i] = (rdp[mp[v]][i] + rdp[mp[v] + 1][i - x.len] * x.p % mod) % mod;
            }
        }
    }

    for (int v : sons) {
        for (Node x : node[v]) {
            Node new_x;
            new_x.len = x.len + 1;

            int ans = 0;
            for (int i = 0; i <= lMax[mp[v] - 1]; ++i) {
                if (ldp[mp[v] - 1][i]) {
                    for (int j = 0; j <= rMax[mp[v] + 1]; ++j) {
                        if (rdp[mp[v] + 1][j]) {
                            ans = (ans + ldp[mp[v] - 1][i] * rdp[mp[v] + 1][j] % mod * inv[i + j + x.len] % mod * x.len % mod) % mod;
                        }
                    }
                }
            }
            
            node[u].push_back(Node(ans * x.p % mod, v, x.len + 1));
        }
    }

    for (int i = 0; i <= cnt + 1; ++i) {
        if (i <= cnt) for (int j = 0; j <= lMax[i]; ++j) ldp[i][j] = 0;
        if (i >= 1)   for (int j = 0; j <= rMax[i]; ++j) rdp[i][j] = 0;
    }
}

int E[MAXN], ans = 0;
int eadd[MAXN];

void dfs2(int u, int fa) {
    ans = (ans + E[u]) % mod;
    for (Node x : node[u]) {
        eadd[x.to] = 0;
    }
    for (Node x : node[u]) {
        eadd[x.to] = (eadd[x.to] + x.p) % mod;
    }

    for (int v : tree[u]) {
        if (v == fa) continue;
        E[v] = (E[u] + (1 - eadd[v] + mod)) % mod;
        dfs2(v, u);
    }
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();

    int c, t;
    cin >> c >> t;
    while (t--) {
        cin >> n;

        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            tree[u].push_back(v);
            tree[v].push_back(u);
        }

        dfs(1, 0);
        dfs2(1, 0);

        cout << ans << '\n';

        for (int i = 1; i <= n; ++i) {
            tree[i].clear();
            node[i].clear();
        }
        ans = 0;
    }
}