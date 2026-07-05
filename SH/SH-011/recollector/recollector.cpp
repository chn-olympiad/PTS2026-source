#include<bits/stdc++.h>
# define int long long
# define rep(i, j, k) for (int i = j; i <= k; ++i)
# define per(i, j, k) for (int i = j; i >= k; --i)
# define ep emplace_back
# define N 5005
# define mod 998244353LL
using namespace std;

int power(int a, int p)
{
	int ans = 1;
	for (; p; p >>= 1) {if (p & 1) (ans *= a) %= mod; (a *= a) %= mod;}
	return ans;
}
int inv[N], invf[N], maxx[N];
vector < int > to[N];
int c, T, n, cnt[N], sz[N], dp[N][N], tmp[N], tmp2[N], ans;
void dfs(int u, int fa)
{
	for (auto v : to[u]) if (v != fa) dfs(v, u);
	memset(tmp, 0, sizeof(tmp));
	tmp[0] = sz[u] = 1;
	cnt[u] = N;
	int al = 0, pl = 0;
	for (auto v : to[u]) if (v != fa)
	{
		per(i, pl, 0) {rep(j, cnt[v], maxx[v]) (tmp[i + j] += tmp[i] * dp[v][j]) %= mod; tmp[i] = 0;}
		cnt[u] = min(cnt[u], cnt[v] + 1); al += cnt[v], pl += maxx[v];
	//	cerr << "AL" << u << ' ' << al << endl;
		sz[u] += sz[v], maxx[u] = max(maxx[u], maxx[v] + 1);
	}
	if (fa) (ans += sz[u]) %= mod;
	// cerr << "DEAL" << u << endl;
	// cerr << sz[u] << ' ' << cnt[u] << ' ' << al << endl;
	// rep(i, 1, sz[u]) cerr << tmp[i] << ' '; cerr << endl;
	if (cnt[u] == N) {dp[u][1] = cnt[u] = invf[u] = maxx[u] = 1; return;}
	for (auto v : to[u]) if (v != fa)
	{
		rep(i, 0, pl) tmp2[i] = tmp[i];
		rep(i, al - cnt[v], pl - maxx[v]) {tmp2[i] = tmp2[i + cnt[v]] * invf[v] % mod; rep(j, cnt[v], maxx[v]) (tmp2[i + j] += mod * mod - tmp2[i] * dp[v][j]) %= mod;
	//	cerr << "TMP" << u << ' ' << v << ' ' << i << endl;
		// rep(t, 1, sz[u]) cerr << tmp2[i] << ' '; cerr << endl;
		}
	//	cerr << "TMP2" << u << ' ' << v << endl;
		// rep(i, 1, sz[u]) cerr << tmp2[i] << ' '; cerr << endl;
		rep(i, al - cnt[v], pl - maxx[v]) rep(j, cnt[v], maxx[v])
		{
			int prob = tmp2[i] * dp[v][j] % mod * inv[i + j] % mod * j % mod; (ans -= sz[v] * prob) %= mod, dp[u][j + 1] += prob;
		}
	}
	rep(i, 1, maxx[u]) dp[u][i] %= mod;
	invf[u] = power(dp[u][cnt[u]], mod - 2);
//	cerr << u << endl; rep(i, 1, sz[u]) cerr << dp[u][i] << ' '; cerr << endl;
}
signed main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
	rep(i, 1, 5000) inv[i] = power(i, mod - 2);
	cin >> c >> T;
	while (T--)
	{
		cin >> n;
		memset(dp, 0, sizeof(dp)), memset(cnt, 0, sizeof(cnt)), memset(maxx, 0, sizeof(maxx)); ans = 0;
		rep(i, 1, n) to[i].clear();
		rep(i, 1, n - 1) {int u, v; cin >> u >> v; to[u].ep(v), to[v].ep(u);}
		if (n == 1) {cout << "0\n"; continue;}
		dfs(1, 0);
		cout << (ans % mod + mod) % mod << '\n';
	}
	return 0;
}
