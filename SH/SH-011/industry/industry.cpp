#include<bits/stdc++.h>
# define ull unsigned long long
# define rep(i, j, k) for (int i = j; i <= k; ++i)
# define per(i, j, k) for (int i = j; i >= k; --i)
# define N 100005
# define B 9971
using namespace std;

vector < int > to[N], vld[N];
int c, n, m, p[2005];
int rk[2005][2005], sk[2005][2005];
int tmp[2005];
ull st[2005];
int num[2005][2005];
ull hashe[2005][2005];
int len[2005];
int maxx[2005];
void dfs(int u, int fa)
{
	maxx[u] = 1; p[u] = fa;
	for (auto v : to[u]) if (v != fa) dfs(v, u), maxx[u] = max(maxx[u], maxx[v] + 1);
	vld[maxx[u]].push_back(u);
	// cerr << "DFS" << u << ' ' << maxx[u] << endl;
}
mt19937 rng(random_device{}());
bool deng(int x, int y){return len[x] == len[y] && hashe[x][len[x]] == hashe[y][len[y]];}
bool cmp(int x, int y)
{
	int pos = min(len[x], len[y]);
	if (hashe[x][pos] == hashe[y][pos]) return len[x] < len[y];
	int l = 0, r = pos;
	while (r - l > 1) {int mid = ((l + r) >> 1); if (hashe[x][mid] == hashe[y][mid]) l = mid; else r = mid;}
	return num[x][r] < num[y][r];
}
int op[2005];
void solvebf()
{
	rep(i, 1, n) st[i] = i;
	shuffle(st + 1, st + n + 1, rng);
	rep(rt, 1, n)
	{
		rep(i, 1, n) vld[i].clear();
		dfs(rt, 0);
		memset(len, 0, sizeof(len));
		int ababa = 0, ttt = 0;
		rep(i, 1, n) if (!vld[i].empty())
		{
			for (auto u : vld[i])
			{
				len[u] = 0;
				for (auto v : to[u]) if (v != p[u]) num[u][++len[u]] = rk[rt][v];
				sort(num[u] + 1, num[u] + len[u] + 1, greater < int > ());
				rep(i, 1, len[u]) hashe[u][i] = hashe[u][i - 1] * B + st[num[u][i]];
			}
			sort(vld[i].begin(), vld[i].end(), cmp);
			rk[rt][vld[i][0]] = ++ababa;
			tmp[ababa] = vld[i][0];
			ttt = ababa;
			for (int j = 1; j < vld[i].size(); ++j) {++ababa; if (!deng(vld[i][j - 1], vld[i][j])) ttt = ababa; rk[rt][vld[i][j]] = ttt, tmp[ababa] = vld[i][j];}
		}
		// rep(i, 1, n) cerr << rk[rt][i] << ' '; cerr << endl;
		int nw = 0, now = 0;
		tmp[n + 1] = 0;
		per(i, n, 1)
		{
			++nw;
			if (rk[rt][tmp[i]] != rk[rt][tmp[i + 1]]) now = nw;
			sk[rt][tmp[i]] = now;
		}
		// rep(i, 1, n) cerr << sk[rt][i] << ' '; cerr << endl;
	}
	rep(i, 1, m)
	{
		int s, t, ooo, ppp, r; cin >> s >> t >> ooo >> ppp >> r; cout << (sk[s][t] <= r) << '\n';
	}
}
namespace sha
{


int d[N];
int st[N][20];
int t1[N], t2[N], timer;
void dfs_sha(int u, int fa)
{
	t1[u] = ++timer;
	st[u][0] = fa; rep(i, 1, 18) st[u][i] = st[st[u][i - 1]][i - 1];
	for (auto v : to[u]) if (v != fa) dfs_sha(v, u);
	t2[u] = timer;
}
bool up(int u, int v){return !u || t1[u] <= t1[v] && t2[u] >= t2[v];}
int lca(int u, int v)
{
	if (up(v, u)) return v; if (up(u, v)) return u;
	per(i, 18, 0) if (!up(st[u][i], v)) u = st[u][i];
	return st[u][0];
}
int dis(int u, int v){return d[u] + d[v] - 2 * d[lca(u, v)] + 1;}
void solvesha()
{
	dfs_sha(1, 0);
	rep(i, 1, m)
	{
		int s, t, ooo, ppp, r; cin >> s >> t >> ooo >> ppp >> r;
		if (ooo == 1 && ppp == 1) cout << dis(s, t) << '\n'; else if (ooo == 1 || ppp == 1) cout << 1 << '\n'; else cout << (s == t) << '\n';
	}
}

}
signed main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	rep(i, 1, n - 1) {int u, v; cin >> u >> v; to[u].push_back(v), to[v].push_back(u);}
	cin >> m;
	if (c >= 5 && c <= 8) solvebf();
	return 0;
}