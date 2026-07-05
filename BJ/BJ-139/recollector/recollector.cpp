#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353;
const int N = 5005;

int t, c, n, inv[N], ans, dp[N][N], f[N], v[N];
vector<int> G[N];
vector<int> can[N];

int quick_pow(int x, int v){
    int res = 1;
    while (v){
        if (v & 1)
            res = (res * x) % mod;
        x = (x * x) % mod, v >>= 1;
    }
    return res;
}

inline int init(){
    for (int i = 1; i < N; i++)
        inv[i] = quick_pow(i, mod - 2);
}

int s, p;

void help(int x, int fa, int pos){
    if (pos == G[x].size()){
        for (int i = 0; i < G[x].size(); i++)
            if (G[x][i] != fa){
                int op = v[i] * inv[s] % mod * p % mod;
                if (dp[x][v[i] + 1] == 0)
                    can[x].push_back(v[i] + 1);
                dp[x][v[i] + 1] += op, f[G[x][i]] += op;
            }
        return;
    }
    if (G[x][pos] == fa)
        help(x, fa, pos + 1);
    else {
        for (int p2: can[G[x][pos]]){
            v[pos] = p2;
            int tmp1 = s, tmp2 = p;
            s += p2;
            if (dp[G[x][pos]][p2] >> 30)
                dp[G[x][pos]][p2] %= mod;
            p = (p * dp[G[x][pos]][p2]) % mod;
            help(x, fa, pos + 1);
            s = tmp1, p = tmp2;
        }
    }
}

void dfs1(int x, int fa){
    if (G[x].size() <= 1 && x != 1){
        dp[x][1] = 1;
        can[x].push_back(1);
        return;
    }
    for (int p: G[x])
        if (p != fa)
            dfs1(p, x);
    s = 0, p = 1;
    help(x, fa, 0);
}

void dfs2(int x, int fa, int s){
    if (fa != 0)
        s += 1 - f[x] % mod;
    ans += s;
    for (int p: G[x])
        if (p != fa)
            dfs2(p, x, s);
}

void solve(){
    cin >> n;
    ans = 0;
    for (int i = 1; i <= n; i++)
        G[i].clear(), can[i].clear();
    memset(dp, 0, sizeof dp);
    memset(f, 0, sizeof f);
    for (int i = 1; i < n; i++){
        int x, y;
        cin >> x >> y;
        G[x].push_back(y);
        G[y].push_back(x);
    }
    dfs1(1, 0);
    dfs2(1, 0, 0);
    cout << (ans % mod + mod) % mod << endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    init();
    cin >> c >> t;
    while (t--)
        solve();
    return 0;
}
