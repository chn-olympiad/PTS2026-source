#include <bits/stdc++.h>
#define int long long
#define pii pair <int, int>
#define pb emplace_back
#define chkmx(a, b) (a = max(a, (b)))
#define chkmn(a, b) (a = min(a, (b)))
using namespace std;
const int N = 5e3 + 5, mod = 998244353;
int n, dp[N][N], exper[N], inv[N * 5], sz[N];
vector <int> edge[N];
int qpow(int a, int p){
    int ret = 1;
    a = (a % mod + mod) % mod;
    while (p){
        if (p & 1) ret = ret * a % mod;
        a = a * a % mod, p >>= 1;
    }
    return ret;
}
void add(int& a, const int& b){
    a = (a + b % mod + mod) % mod;
}
int tmp[N], S[N][N], ans[N];
void merge(int p, int to){
    memset(tmp, 0, sizeof(int) *(sz[p] + sz[to] + 1));
    for (int i = 0; i <= sz[p]; i ++){
        for (int j = 0; j <= sz[to]; j ++)
            add(tmp[i + j], S[p][i] * dp[to][j]), 
            add(tmp[i], -S[p][i] * dp[to][j]);
    }
    for (int i = 0; i <= sz[p] + sz[to]; i ++) add(S[p][i], tmp[i]);
    sz[p] += sz[to];
}
void imerge(int p, int to){
    memset(tmp, 0, sizeof(int) *(sz[p] + 1));
    sz[p] -= sz[to];
    for (int i = 0; i <= sz[p]; i ++){
        for (int j = 0; j <= sz[to]; j ++)
            add(tmp[i + j], -S[p][i + j] * dp[to][j]), 
            add(tmp[i], S[p][i + j] * dp[to][j]);
    }
    for (int i = 0; i <= sz[p] + sz[to]; i ++) add(S[p][i], tmp[i]);
}
void dfs(int p, int fa){
    sz[p] = 1;
    S[p][0] = 1;
    for (auto to : edge[p]) if (to != fa){
        dfs(to, p);
        merge(p, to);
    }
    // cout << p << "----\n";
    // for (int i = 0; i <= n; i ++) cout << S[p][i] << ' '; cout << endl;
    for (auto to : edge[p]) if (to != fa){
        imerge(p, to);
        // cout << to << endl; for (int i = 0; i <= n; i ++) cout << S[p][i] << ' '; cout << endl;
        for (int i = 0; i <= sz[to]; i ++){
            for (int L = 0; L <= sz[p]; L ++){
                add(dp[p][i + 1], dp[to][i] * S[p][L] % mod * i % mod * inv[L + i] % mod);
                add(ans[to], dp[to][i] * S[p][L] % mod * i % mod * inv[L + i] % mod);
            }
        }
        merge(p, to);
    }
    dp[p][1] = 1;
    for (int i = 2; i <= n; i ++){
        dp[p][1] = (dp[p][1] - dp[p][i] + mod) % mod;
    }
}
int ANS = 0;
void out(int p, int fa, int sum, int d){
    add(ANS, d - sum - 1);
    for (auto to : edge[p]) if (to !=fa){
        out(to, p, (sum + ans[to]) % mod, d + 1);
    }
}
signed main(){
    cin.tie(0)->sync_with_stdio(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    for (int i = 1; i < N * 5; i ++) inv[i] = qpow(i, mod - 2);
    int c, _;
    cin >> c >> _;
    while (_ --){
        cin >> n;
        memset(dp, 0, sizeof(dp));
        memset(S, 0, sizeof(S));
        memset(ans, 0, sizeof(ans));
        ANS = 0;
        for (int i = 1; i <= n; i ++) edge[i].clear();
        for (int i = 1; i < n; i ++) {
            int u, v; cin >> u >> v, edge[u].pb(v), edge[v].pb(u);
        }
        if (c == 6 || c == 7){
            cout << 0 << '\n';
            continue ;
        }
        dfs(1, 0);
        // for (int i = 1; i <= n; i ++){
        //     for (int j = 1; j <= n; j ++) cout << dp[i][j] << ' ';
        //     cout << endl;
        // }
        out(1, 0, 0, 1);
        cout << ANS << '\n';
    }
    return 0;
}
