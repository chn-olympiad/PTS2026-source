/*
What the fucking is the T1 saying?
I cannot understand£¡£¡£¡ 
*/
#include <iostream>
#include <algorithm>
#include <vector>
#define fir first
#define sec second
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
const int Mod = 998244353;
const int N = 5010;
inline ll fp (ll a, ll b)
{
	ll ans = 1;
	while (b)
	{
		if (b & 1) ans = (1ll * ans * a) % Mod;
		a = (1ll * a * a) % Mod;
		b >>= 1;
	}
	return ans;
}
int c, t, n;
vector<int> g[N];
int fa[N], l[N], dpp[N];
pii dp[N];
pii p[N];
bool cmp (pii a, pii b)
{
	return a.fir > b.fir;
}
int si[N], hs[N];
inline void dfs1 (int u, int f)
{
	si[u] = 1;
	l[u] = 1;
	dpp[u] = dpp[f] + 1;
	dp[u] = {dp[f].fir + 1, u}, fa[u] = f;
	for (auto v:g[u])
	{
		if (v == f) continue;
		dfs1 (v, u);
		si[u] += si[v];
		if (si[hs[u]] < si[v]) hs[u] = v;
	}	
}

ll ans = 0;
inline void dfs2 (int pos, int cnt, ll sum)
{
//	cout << pos << " " << cnt << "\n";
	if (pos == 1) 
	{
		ans = (ans + (cnt * sum % Mod)) % Mod;
		return ;
	}
	dfs2 (fa[pos], cnt + 1, sum * ((p[pos].sec - p[pos].fir) % Mod * fp (p[pos].sec, Mod - 2) % Mod) % Mod);
	dfs2 (fa[pos], cnt, sum * (p[pos].first % Mod * fp (p[pos].second, Mod - 2) % Mod) % Mod);
}
int main()
{
	ios::sync_with_stdio (0), cin.tie (0), cout.tie (0);
	freopen ("recollector.in", "r", stdin);
	freopen ("recollector.out", "w", stdout);
//cout << (136 * fp (20, Mod - 2)) % Mod;
	cin >> c >> t;
	while (t--)
	{
		cin >> n;
		bool F1 = 1; 
		for (int i = 1; i <= n - 1; i++)
		{
			int u, v;
			cin >> u >> v;
			if (u != i || v != i + 1) F1 = 0;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if (F1)
		{
			cout << 0 << "\n";
			continue;
		}
		dfs1 (1, 0);
		sort (dp + 1, dp + n + 1, cmp);
		for (int i = 1; i <= n; i++)
		{
			if (g[dp[i].sec].size() == 1) continue;
			int u = dp[i].sec;
			int mx = 0, b = 0;
			for (auto v:g[u])
				if (v != fa[u])
					b += l[v], mx = max (mx, l[v]);
			for (auto v:g[u])
				if (v != fa[u])
					p[v] = {l[v], b}; 
			l[u] = mx + 1;
		}
//		for (int i = 1; i <= n; i++) cout << p[i].first << " " << p[i].second << "\n";
		ll res = 0;
		ans = 0;
		for (int i = 2; i <= n; i++)
		{
			ans = 0;
			dfs2 (i, 0, 1);
//			cout << ans << "\n";
			res += ans;
		}
		cout << res % Mod << "\n"; 
		for (int i = 1; i <= n; i++) g[i].clear(), p[i] = dp[i] = {0, 0}, dpp[i] = 0, fa[i] = 0, l[i] = 0;
	}
	return 0;
}
/*
0 5
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
19
7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 19
5 9
18
16 13
3 6
9 1
2 1
12 1
11 4
7 17
8 6
8 12
2 4
11 17
14 15
5 6
10 7
7 13
13 14
18 8
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
18
3 5
15 11
17 1
10 7
16 4
10 16
1 2
8 4
4 14
13 15
9 10
11 5
7 2
13 4
14 12
15 18
6 8


*/


