#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
#define len(x) ((int)((x).size()))
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

const int MOD = 998244353;

ll qpow(ll a, ll b){
    ll res = 1;
    while (b){
        if (b & 1) (res *= a) %= MOD;
        (a *= a) %= MOD; b >>= 1;
    }
    return res;
}

ll invx[5005];

int n;
vector <int> e[5005];
int sz[5005], mn[5005], mx[5005];
ll dp[5005][5005];
ll p[5005];
ll f[5005], g[5005];
int a[5005], b[5005];
ll sum[5005];
ll ans;

void norm(ll &x){ if (x >= MOD) x -= MOD; if (x < 0) x += MOD;}

void dfs(int u, int par){
    sz[u] = 1;
    if (len(e[u]) - (par != -1) == 0){
        // cerr << "processing " << u << endl;
        // cerr << "size " << sz[u] << endl;
        dp[u][1] = 1;
        mn[u] = mx[u] = 1;
        // cerr << "final res (" << mn[u] << ", " << mx[u] << ")" << endl;
        // for (int i = mn[u]; i <= mx[u]; i++) cerr << dp[u][i] << ' ';
        // cerr << endl;
        // for (auto v: e[u]) if (v != par){
        //     cerr << "p[" << v << "] = " << p[v] << endl;
        // }
        return ;
    }
    for (auto v: e[u]) if (v != par){
        dfs(v, u);
        sz[u] += sz[v];
    }

    // cerr << "processing " << u << endl;
    // cerr << "size " << sz[u] << endl;

    for (int i = 0; i <= sz[u]; i++){
        f[i] = 0;
    }
    f[0] = 1;

    int now = 0;
    for (auto v: e[u]) if (v != par){
        for (int j = now; j >= 0; j--){
            int x = f[j];
            f[j] = 0;
            for (int i = mn[v]; i <= mx[v]; i++){
                norm(f[j + i] += x * dp[v][i] % MOD);
            }
        }
        now += mx[v];
    }
    // cerr << "general f" << endl;
    // for (int i = 0; i <= now; i++) cerr << f[i] << ' ';
    // cerr << endl;

    for (int i = 0; i <= sz[u]; i++){
        dp[u][i] = 0;
    }
    for (auto v: e[u]) if (v != par){
        ll inv = qpow(dp[v][mn[v]], MOD - 2);
        p[v] = 0;
        for (int i = 0; i <= now - mx[v]; i++){
            g[i] = (inv * f[i + mn[v]]) % MOD;
            for (int j = mn[v]; j <= mx[v]; j++){
                ll x = g[i] * dp[v][j] % MOD;
                norm(f[i + j] -= x);
                ll w = x * invx[i + j] % MOD * j % MOD;
                norm(p[v] += w);
                norm(dp[u][j + 1] += w);
            }
        }

        // cerr << "canceled " << v << endl;
        // cerr << "now f" << endl;
        // for (int i = 0; i <= now - mx[v]; i++) cerr << g[i] << ' ';
        // cerr << endl;
        for (int i = now - mx[v]; i >= 0; i--){
            for (int j = mn[v]; j <= mx[v]; j++){
                norm(f[i + j] += (g[i] * dp[v][j]) % MOD);
            }
        }
    }
    mn[u] = 1e9, mx[u] = -1e9;
    for (int i = 0; i <= sz[u]; i++){
        if (dp[u][i] != 0){
            mn[u] = i;
            break;
        }
    }
    for (int i = sz[u]; i >= 0; i--){
        if (dp[u][i] != 0){
            mx[u] = i;
            break;
        }
    }
}
void push(int u, int par){
    for (auto v: e[u]) if (v != par){
        norm(sum[v] = sum[u] + 1 - p[v]);
        norm(ans += sum[v]);
        push(v, u);
    }
}

void solve(){
    cin >> n;
    for (int i = 1; i <= n; i++) e[i].clear();
    for (int i = 0; i < n - 1; i++){
        int u, v; cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, -1);
    ans = 0;
    push(1, -1);
    cout << ans << "\n";
}

int main(){
    assert(freopen("recollector.in", "r", stdin));
    assert(freopen("recollector.out", "w", stdout));

    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    for (int i = 1; i <= 5000; i++) invx[i] = qpow(i, MOD - 2);

    int c, t; cin >> c >> t;
    while (t--) solve();

    return 0;
}
// chennie bless me