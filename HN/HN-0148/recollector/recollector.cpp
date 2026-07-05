#include <bits/stdc++.h>

using namespace std;

const int N = 5050;
const int T = 8200;
const int mod = 998244353;
const int G = 3;

int c, t, n, inv[N], siz[N], ans;
int f[N][N], g[T], sum[N], pre[N][T], suf[N][T];
vector<int> e[N], son[N];

int rev[T];

int qpow(int a, int k) {
    int res = 1;
    while (k) {
        if (k & 1) {
            res = 1ll * res * a % mod;
        }
        a = 1ll * a * a % mod;
        k >>= 1;
    }
    return res;
}

void ntt(int a[], int tot, int sign = 1) {
    for (int i = 0; i < tot; i++) {
        if (i < rev[i]) {
            swap(a[i], a[rev[i]]);
        }
    }
    static int iG = qpow(G, mod - 2);
    for (int i = 1; i < tot; i *= 2) {
        int wn = qpow(sign == 1 ? G : iG, (mod - 1) / (i * 2));
        for (int j = 0; j < tot; j += i * 2) {
            int w = 1;
            for (int k = 0; k < i; k++) {
                int x = a[j + k], y = 1ll * w * a[j + k + i] % mod;
                a[j + k] = x + y < mod ? x + y : x + y - mod;
                a[j + k + i] = x - y >= 0 ? x - y : x - y + mod;
                w = 1ll * w * wn % mod;
            }
        }
    }
    if (sign == -1) {
        int itot = qpow(tot, mod - 2);
        for (int i = 0; i < tot; i++) {
            a[i] = 1ll * a[i] * itot % mod;
        }
    }
}

void mul(int n, int a[], int m, int b[], int c[]) {
    if (1ll * n * m <= 6000) {
        fill(c, c + n + m + 1, 0);
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                c[i + j] = (c[i + j] + 1ll * a[i] * b[j]) % mod;
            }
        }
        return ;
    }

    int bit = 0, tot = 1;
    while (tot <= n + m) {
        bit++;
        tot *= 2;
    }
    for (int i = 1; i < tot; i++) {
        rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << bit - 1);
    }

    fill(a + n + 1, a + tot, 0);
    fill(b + m + 1, b + tot, 0);
    ntt(a, tot);
    ntt(b, tot);
    for (int i = 0; i < tot; i++) {
        c[i] = 1ll * a[i] * b[i] % mod;
    }
    ntt(c, tot, -1);
}

mt19937 gen(time(0));

void dfs(int u, int fa) {
    son[u].clear();
    siz[u] = 1;
    for (int v : e[u]) {
        if (v == fa) {
            continue;
        }
        dfs(v, u);
        siz[u] += siz[v];
        son[u].push_back(v);
    }
    if (son[u].empty()) {
        f[u][1] = 1;
        return ;
    }

    shuffle(son[u].begin(), son[u].end(), gen);

    int cnt = son[u].size();
    pre[0][0] = 1;
    for (int i = 1; i <= cnt; i++) {
        int v = son[u][i - 1];
        sum[i] = sum[i - 1] + siz[v];
        fill(pre[i], pre[i] + sum[i] + 1, 0);
        for (int j = 1; j <= siz[v]; j++) {
            for (int k = 0; k <= sum[i - 1]; k++) {
                pre[i][j + k] = (pre[i][j + k] + 1ll * f[v][j] * pre[i - 1][k]) % mod;
            }
        }
    }
    
    suf[cnt + 1][0] = 1;
    for (int i = cnt; i >= 1; i--) {
        int v = son[u][i - 1];
        fill(suf[i], suf[i] + sum[cnt] - sum[i - 1] + 1, 0);
        for (int j = 1; j <= siz[v]; j++) {
            for (int k = 0; k <= sum[cnt] - sum[i]; k++) {
                suf[i][j + k] = (suf[i][j + k] + 1ll * f[v][j] * suf[i + 1][k]) % mod;
            }
        }
    }

    ans = (ans + siz[u] - 1) % mod;
    fill(f[u] + 1, f[u] + siz[u] + 1, 0);
    for (int i = 1; i <= cnt; i++) {
        int v = son[u][i - 1];
        mul(sum[i - 1], pre[i - 1], sum[cnt] - sum[i], suf[i + 1], g);
        for (int j = 1; j <= siz[v]; j++) {
            for (int k = 0; k < siz[u] - siz[v]; k++) {
                int p = 1ll * f[v][j] * g[k] % mod * j % mod * inv[j + k] % mod;
                f[u][j + 1] = (f[u][j + 1] + p) % mod;
                ans = (ans - 1ll * p * siz[v] % mod + mod) % mod;
            }
        }
    }
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    
    cin >> c >> t;
    while (t--) {
        cin >> n;
        fill(e + 1, e + n + 1, vector<int>());
        for (int i = 1, u, v; i < n; i++) {
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }

        inv[1] = 1;
        for (int i = 2; i <= n; i++) {
            inv[i] = 1ll * (mod - 1) * (mod / i) % mod * inv[mod % i] % mod;
        }

        ans = 0;
        dfs(1, 0);

        cout << ans << '\n';
    }
    return 0;
}