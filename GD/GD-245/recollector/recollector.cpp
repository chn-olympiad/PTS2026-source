#include <bits/stdc++.h>
#define int ll
#define fi first
#define endl '\n'
#define se second
#define il inline
#define pb push_back
#define INF 0x3f3f3f3f
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 0
#else
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
#endif
typedef long long ll;
typedef pair<int, int> pii;
const int N = 5e3 + 10;
const int mod = 998244353;
int qpow(int a, int p)
{
    int res = 1ll;
    while (p)
    {
        if (p & 1ll) res = res * a % mod;
        a = a * a % mod;
        p >>= 1ll;
    }
    return res;
}
il int inv(int x) { return qpow(x, mod - 2); }
int n, ans, siz[N], dp[N][N], f[N][N], g[N];
vector<int> G[N];
void dfs(int u, int fa)
{
    siz[u] = 1, f[u][0] = 1;
	if (G[u].size() == 1 && u != 1) return dp[u][1] = 1, void();
    for (auto v : G[u])
    {
        if (v == fa) continue;
        dfs(v, u), siz[u] += siz[v];
	}
    for (auto v : G[u])
    {
    	if (v == fa) continue;
    	for (int i = 0; i <= n; i++) f[u][i] = 0;
    	f[u][0] = 1;
    	for (auto vv : G[u])
	    {
	        if (vv == fa || vv == v) continue;
	        for (int i = 0; i <= n; i++) g[i] = f[u][i], f[u][i] = 0;
	        for (int i = 0; i <= n; i++)
	        	for (int j = 0; j <= i; j++)
	        		(f[u][i] += dp[vv][j] * g[i - j] % mod) %= mod;
	    }
	    int tot = 0;
    	for (int i = 0; i <= n; i++)
    	{
		    int t = 0;
		    for (int j = 0; j <= n; j++) (t += f[u][j] * inv(j + i)) %= mod;
    		int p = dp[v][i] * i % mod * t % mod;
    		(tot += p) %= mod, (dp[u][i + 1] += p) %= mod;
		}
		(ans += tot * (siz[u] - siz[v] - 1) % mod) %= mod;
	}
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int Cas, T;
    cin >> Cas >> T;
    while (T--)
    {
    	memset(dp, 0, sizeof dp);
    	memset(f, 0, sizeof f);
        cin >> n, ans = 0;
        for (int i = 1; i <= n; i++) G[i].clear();
        for (int i = 1, u, v; i < n; i++)
            cin >> u >> v, G[u].pb(v), G[v].pb(u);
        dfs(1, -1);
        cout << ans << endl;
    }
    return 0;
}
