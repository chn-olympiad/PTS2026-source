#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 5005;
const int mod = 998244353;

int c, T, n, inv[N];
int f[N][N], ff[N][N], g[N][N], gg[N][N], F[N], FF[N];
int sz[N], mx[N], rsz[N];
vector<int> v[N];

int qpow(int a, int b) {
    int ans = 1;
    while (b) {
        if (b & 1) ans = ans * a % mod;
        b >>= 1;
        a = a * a % mod;
    }
    return ans;
}

/*void dfs(int x, int fa) {
    sz[x] = 1;
    int sum = 0;
    for (int y : v[x]) {
        if (y == fa) continue;
        dfs(y, x);
        sz[x] += sz[y];
        sum = (sum + f[y]) % mod;
    }
    sum = qpow(sum, mod - 2);
    for (int y : v[x]) {
        if (y == fa) continue;
        f[x] = (f[x] + f[y] * f[y] % mod * sum % mod) % mod;
        ans = (ans + (1 - f[y] * sum % mod + mod) % mod * sz[y] % mod) % mod;
    }
    f[x] = (f[x] + 1) % mod;
}*/

void dfs(int x, int fa) {
    sz[x] = 0, mx[x] = 1, rsz[x] = 1;
    for (int y : v[x]) {
        if (y == fa) continue;
        dfs(y, x);
        mx[x] = max(mx[x], mx[y] + 1);
        sz[x] += mx[y];
        rsz[x] += rsz[y];
    }
    if (rsz[x] == 1) {
        g[x][1] = 1;
        return;
    }
    int allsz = sz[x], allmx = mx[x];
    for (int i = 0; i <= allmx; i++)
        g[x][i] = gg[x][i] = 0;
    for (int yy : v[x]) {
        if (yy == fa) continue;
        sz[x] = 0, mx[x] = 1;
        for (int i = 0; i <= allsz; i++)
            f[x][i] = ff[x][i] = 0;
        f[x][0] = 1;
        for (int y : v[x]) {
            if (y == fa || y == yy) continue;
            for (int i = 0; i <= sz[x] + mx[y]; i++)
                F[i] = FF[i] = 0;
            for (int i = 0; i <= sz[x]; i++) {
                for (int j = 1; j <= mx[y]; j++) {
                    F[i + j] = (F[i + j] + f[x][i] * g[y][j] % mod) % mod;
                    FF[i + j] = (FF[i + j] + g[y][j] * ff[x][i] % mod + f[x][i] * gg[y][j] % mod) % mod;
                   // FF[i + j] = (FF[i + j] + f[x][i] * g[y][j] % mod * (ff[x][i] + gg[y][j]) % mod) % mod;
                }
            }
            mx[x] = max(mx[x], mx[y] + 1);
            sz[x] += mx[y];
            for (int i = 0; i <= sz[x]; i++)
                f[x][i] = F[i], ff[x][i] = FF[i];
        }
        for (int i = 1; i <= mx[yy]; i++) {
            for (int j = 0; j <= sz[x]; j++) {
                g[x][i + 1] = (g[x][i + 1] + g[yy][i] * f[x][j] % mod * i % mod * inv[i + j] % mod) % mod;
                gg[x][i + 1] = (gg[x][i + 1] + i % mod * inv[i + j] % mod * (g[yy][i] * ff[x][j] % mod + f[x][j] * gg[yy][i] % mod + f[x][j] * g[yy][i] % mod * (rsz[x] - 1 - rsz[yy]) % mod) % mod) % mod;
                //gg[x][i + 1] = (gg[x][i + 1] + g[yy][i] * f[x][j] % mod * i % mod * inv[i + j] % mod * (gg[yy][i] + ff[x][j] + rsz[x] - 1 - rsz[yy]) % mod) % mod;
            }
        }
    }
    sz[x] = allsz, mx[x] = allmx;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        v[i].clear();
    for (int i = 1, x, y; i < n; i++) {
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    int ans = 0;
    for (int i = 1; i <= mx[1]; i++)
        ans = (ans + gg[1][i]) % mod;
    cout << (ans + mod) % mod << '\n';
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    inv[1] = 1;
    for (int i = 2; i < N; i++)
        inv[i] = (mod - mod / i * inv[mod % i] % mod) % mod;
    cin >> c >> T;
    while (T--) solve();
    return 0;
}