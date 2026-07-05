#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5, K = 25;
int rtd[N];
int c, n, q, rnk[N];
int f[N][K], dep[N];
vector <int> edge[N];

void dfs(int u, int fa, int d)
{
	int i;
	f[u][0] = fa;
	dep[u] = 1;
	rtd[u] = d;
	
	for(i = 1; i <= 19; i++)
		f[u][i] = f[f[u][i - 1]][i - 1];
	
	for(i = 0; i < edge[u].size(); i++)
	{
		int v = edge[u][i];
		if(v == fa) continue;
		dfs(v, u, d + 1);
		dep[u] = max(dep[u], dep[v] + 1);
	}
}

int lca(int u, int v)
{
	if(rtd[u] < rtd[v]) swap(u, v);
	int i;
	
	i = 19;
	while(rtd[u] != rtd[v])
	{
		if(rtd[f[u][i]] < rtd[v]) continue;
		u = f[u][i];
		i--;
	}
	if(u == v) return u;
	
	while(i >= 0)
	{
		if(f[u][i] == f[v][i]) continue;
		u = f[u][i], v = f[v][i];
		i--;
	}
	return f[u][0];
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	int i, u, v;
	int s, t, ox, oy, r;
	cin >> c >> n;
	
	for(i = 1; i < n; i++)
	{
		cin >> u >> v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	
	dfs(1, -1, 1);
	cin >> q;
	
	int root;
	if(dep[1] == 1) root = 1;
	else root = edge[1][0];
	
	while(q--)
	{
		cin >> s >> t >> ox >> oy >> r;
		int d = rtd[s] + rtd[t] - 2 * rtd[lca(s, t)] + 1;
		
		if(ox == 0 && oy == 0 && s == t)
		{
			cout << "1\n";
			continue;
		}
		
		if(r == 1)
		{
			if(ox == 0 && oy == 0) cout << 0;
			if(ox == 0 && oy == 1) cout << 1;
			if(ox == 1 && oy == 0) cout << 1;
			if(ox == 1 && oy == 1) cout << d;
		}
		else if(n >= 1e5)
		{
			if(ox == 0 && oy == 0) cout << (int)(d == r);
			if(ox == 0 && oy == 1) cout << min(r, d);
			if(ox == 1 && oy == 0) cout << min(r, d);
			if(ox == 1 && oy == 1) cout << (d + d - min(r, d) + 1) * min(r, d) / 2;
		}
		
		cout << "\n";
	}
	return 0;
}