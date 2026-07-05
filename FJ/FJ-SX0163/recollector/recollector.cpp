# include<bits/stdc++.h>

# define min(a, b) ((a) < (b) ? (a) : (b))
# define int long long
# define N 5005

using namespace std;

const int Mod = 998244353;

int c, T, n;
int inv[N];
vector<int> to[N];

inline int mul(int a, int b) {
    int ans = 1, base = a;
    while (b) {
        if (b & 1) ans = ans * base % Mod;
        base = base * base % Mod;
        b >>= 1;
    }
    return ans;
}

int f[N][N], g[N][N], h[N], p[N][N], s[N], dis[N];

inline void init() {
    memset(f, 0, sizeof(f));
    memset(g, 0, sizeof(g));
    memset(h, 0, sizeof(h));
    memset(p, 0, sizeof(p));
    memset(s, 0, sizeof(s));
    memset(dis, 0, sizeof(dis));
    for (int i = 1; i <= n; i ++)
        to[i].clear();
    for (int i = 1; i <= n; i ++)
        inv[i] = mul(i, Mod - 2);
}

inline void dfs(int x, int fa) {
    s[x] = 1;
    f[x][0] = 1;
    int flag = 0;
    for (int i = 0; i < to[x].size(); i ++) {
        int y = to[x][i];
        if (y == fa) continue;
        flag ++;
    }
    if (! flag)
        g[x][1] = 1;
    for (int i = 0; i < to[x].size(); i ++) {
        int y = to[x][i];
        if (y == fa) continue;
        dfs(y, x);
        for (int j = 0; j <= s[x]; j ++) {
            for (int k = 0; k <= s[y]; k ++) {
                p[x][j + k] += f[x][j] * g[y][k] % Mod;
        if (T == 0 && x == 2) {
   /* cout << x << "\n";
    for (int j = 0; j <= s[x]; j ++)
        cout << f[x][j] % Mod << " ";
    cout << "\n";*/
        }
            }
        }
        for (int j = 0; j <= s[x] + s[y]; j ++)
            f[x][j] = p[x][j], p[x][j] = 0;
        s[x] += s[y];
    }
    for (int i = 0; i < to[x].size(); i ++) {
        int y = to[x][i];
        if (y == fa) continue;
        for (int j = 0; j <= s[x]; j ++) {
            for (int k = 0; k <= min(j, s[y]); k ++) {
                g[x][k + 1] += f[x][j] * g[y][k] % Mod * k % Mod * inv[j] % Mod;
            }
        }
    }
    for (int i = 0; i < to[x].size(); i ++) {
        int y = to[x][i];
        if (y == fa) continue;
        for (int j = 0; j <= s[x]; j ++) {
            for (int k = 0; k <= min(j, s[y]); k ++) {
                h[y] = (h[y] + f[x][j] * g[y][k] % Mod * (j - k) % Mod * inv[j] % Mod) % Mod;
            }
        }
    }
}

inline void ask(int x, int fa) {
    dis[x] = dis[fa] + h[x];
    for (int i = 0; i < to[x].size(); i ++) {
        int y = to[x][i];
        if (y == fa) continue;
        ask(y, x);
    }
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
  
    ios :: sync_with_stdio(false);

    cin >> c >> T;
    while (T --) {
        cin >> n;
        init();
        for (int i = 1; i < n; i ++) {
            int u, v;
            cin >> u >> v;
            to[u].push_back(v);
            to[v].push_back(u);
        }
        dfs(1, 0);
        ask(1, 0);
        int ans = 0;
        for (int i = 1; i <= n; i ++)
            ans = (ans + dis[i]) % Mod;
        cout << ans % Mod << "\n";
    }

    return 0;
}
