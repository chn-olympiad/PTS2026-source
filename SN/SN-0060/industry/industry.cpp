#include<bits/stdc++.h>

using namespace std;

#define N 100005

int n, q, dep[N], fa[N][21];
vector<int> g[N];

void dfs(int u, int father)
{
	fa[u][0] = father;
	for(int i = 1; i <= 20; i++)fa[u][i] = fa[fa[u][i - 1]][i - 1];
	dep[u] = dep[fa[u][0]] + 1;
	for(auto v : g[u])if(v != father)dfs(v, u);
}

int LCA(int u, int v)
{
	if(dep[u] < dep[v])swap(u, v);
	for(int i = 20; i >= 0; i--)if(dep[fa[u][i]] >= dep[v])u = fa[u][i];
	if(u == v)return u;
	for(int i = 20; i >= 0; i--)if(fa[u][i] != fa[v][i])u = fa[u][i], v = fa[v][i];
	return fa[u][0];
}
int dis(int u, int v){int lca = LCA(u, v); return dep[u] + dep[v] - dep[lca] - dep[fa[lca][0]];}

signed main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c;
	cin >> c >> n;
	int u, v, ox, oy, r;
	for(int i = 1; i < n; i++)cin >> u >> v, g[u].push_back(v), g[v].push_back(u);
	dfs(1, 0);
	cin >> q;
	while(q--)
	{
		cin >> u >> v >> ox >> oy >> r;
		if(!ox && !oy && u != v)cout << "0\n";
		else if((ox ^ oy) == 1)cout << "1\n";
		else cout << dis(u, v) << "\n";
	}
	return 0;
}
