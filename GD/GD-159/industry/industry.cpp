#include<bits/stdc++.h>
#define pa pair<int,int>
#define fi first
#define se second
#define mk make_pair
#define ull unsigned long long
#define bh(x) (((1ll * x.fi) << 20) + x.se)
#define ls ch[now][0]
#define rs ch[now][1]
#define mid ((l + r) >> 1)
using namespace std;
const int N = 100010, M = 2010;
int c, n, m;
int md[N], dep[N], fa[N][22], tot = 0;
int f[M][M], h[M][M];
pa w[M];
vector<int>e[N];
vector<int> get(int s, int t, int p, int o)
{
	if(!o)return {s};
	vector<int>res = {s, t};
	if(s != t)res.push_back(p);
	vector<int>bac;
	sort(res.begin(), res.end());
	for(int i = 0; i < res.size(); i++)
		if(!i || res[i] != res[i - 1])
			bac.push_back(res[i]);
	return bac;
}
void dfs(int now, int fat)
{
	fa[now][0] = fat;
	for(int i = 1; i <= 20; i++)fa[now][i] = fa[fa[now][i - 1]][i - 1];
	md[now] = dep[now];
	for(int to : e[now])
		if(to != fat)
		{
			dep[to] = dep[now] + 1;
			dfs(to, now);
			md[now] = max(md[now], md[to]);
		}
}
int lca(int u, int v)
{
	if(dep[u] < dep[v])swap(u, v);
	for(int i = 20; i >= 0; i--)
		if(dep[u] - (1 << i) >= dep[v])
			u = fa[u][i];
	if(u == v)return u;
	for(int i = 20; i >= 0; i--)
		if(fa[u][i] != fa[v][i])
			u = fa[u][i], v = fa[v][i];
	return fa[u][0];
}
vector<int> get(pa x)
{
	vector<int>res;
	for(int to : e[x.se])
		if(to != x.fi)
			res.push_back(h[x.se][to]);
	sort(res.begin(), res.end());
	return res;
}
bool cmp(pa x, pa y)
{
	vector<int>sx = get(x), sy = get(y);
	for(int i = 0; i < sx.size() && i < sy.size(); i++)
	{
		if(sx[i] < sy[i])return 1;
		if(sx[i] > sy[i])return 0;
	}
	return sx.size() > sy.size();
}
vector<pa>dp[N];
void dg(int now, int fa)
{
	if(fa)w[now] = mk(h[fa][now], now);
	for(int to : e[now])
		if(to != fa)
			dg(to, now);
}
int main()
{
	freopen("industry.in", "r", stdin); freopen("industry.out", "w", stdout);
	scanf("%d", &c);
	scanf("%d", &n);
	for(int i = 1; i < n; i++)
	{
		int u, v;
		scanf("%d%d", &u, &v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	scanf("%d", &m);
	if(c == 1)
	{
		int p;
		for(int i = 1; i <= n; i++)
			if(e[i].size() == n - 1)
				p = i;
		for(int i = 1; i <= m; i++)
		{
			int s, t, ox, oy, r;
			scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			vector<int>x = get(s, t, p, ox), y = get(t, s, p, oy);
			int ans = 0;
			for(int to : x)
				for(int tt : y)
					ans += (to == tt || r >= 3 || (r >= 2 && (tt == p || to == p)));
			printf("%d\n", ans);
		}
		return 0;
	}
	dep[1] = 1;
	dfs(1, 0);
	if(c == 2)
	{
		for(int i = 1; i <= m; i++)
		{
			int s, t, ox, oy, r;
			scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			if(!ox && !oy)printf("%d\n", (s == t));
			else if(ox + oy == 1)printf("1\n");
			else
			{
				int lc = lca(s, t);
				printf("%d\n", dep[s] + dep[t] - 2 * dep[lc] + 1);
			}
		}
		return 0;
	}
	if(c >= 5 && c <= 8)
	{
		for(int i = 1; i <= n; i++)
		{
			dep[i] = 1;
			dfs(i, 0);
			for(int to : e[i])
				dp[md[to]].push_back(mk(i, to));
		}
		tot = 1000000000;
		for(int i = 1; i <= n; i++)
		{
			sort(dp[i].begin(), dp[i].end(), cmp);
			tot -= 2 * n;
			for(int j = 0; j < dp[i].size(); j++)
			{
				int k = j;
				while(k + 1 < dp[i].size() && !cmp(dp[i][k + 1],dp[i][k]) && !cmp(dp[i][k], dp[i][k + 1]))k++;
				for(int s = j; s <= k; s++)h[dp[i][s].fi][dp[i][s].se] = tot;
				tot += k - j + 1;
				j = k;
			}
		}
		for(int i = 1; i <= n; i++)
		{
			dg(i, 0);
			w[i] = mk(0, i);
			sort(w + 1, w + 1 + n);
			for(int j = 1; j <= n; j++)
			{
				int k = j;
				while(k < n && w[k + 1].fi == w[k].fi)k++;
				for(int s = j; s <= k; s++)f[i][w[s].se] = j;
				j = k;
			}
		}
		while(m--)
		{
			int s, t, ox, oy, r;
			scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			printf("%d\n", (f[s][t] <= r));
		}
		return 0;
	}
	return 0;
}
