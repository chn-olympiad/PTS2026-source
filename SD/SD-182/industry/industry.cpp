#include<bits/stdc++.h>
using namespace std;
#define int long long

// 考虑如何快速比较大小
// 发现这个形式有点难维护

#define pii pair<int,int>
#define fi first
#define se second

const int maxn = 5010;
int n,m,id;
vector<int> G[maxn];
mt19937 rng(time(0));

int dep[maxn],f[20][maxn],siz[maxn];
void dfs(int u,int fa)
{
	siz[u] = 1;
	dep[u] = dep[fa] + 1;
	f[0][u] = fa;
	for(int v : G[u]) if(v != fa) dfs(v,u),siz[u] += siz[v];
}
int lca(int u,int v)
{
	if(dep[u] < dep[v]) swap(u,v);
	for(int i = 15;i >= 0;i--) if(dep[f[i][u]] >= dep[v]) u = f[i][u];
	if(u == v) return u;
	for(int i = 15;i >= 0;i--) if(f[i][u] != f[i][v]) u = f[i][u],v = f[i][v];
	return f[0][u];
}

bool check(int u,int v)
{
	if(dep[u] < dep[v]) return 1;
	if(dep[u] > dep[v]) return 0;
	if(siz[u] > siz[v]) return 1;
	return rng() % 2;
}

void solve_eas()
{
	cin >> n;
	for(int u,v,i = 1;i < n;i++)
	{
		cin >> u >> v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	cin >> m;
	for(int i = 1;i <= m;i++)
	{
		int s,t,oa,ob,r;
		cin >> s >> t >> oa >> ob >> r;
		dfs(s,0);
		for(int j = 1;j <= 15;j++)
			for(int k = 1;k <= n;k++)
				f[j][k] = f[j - 1][f[j - 1][k]];
		int cnt = 0;
		for(int j = 1;j <= n;j++) if(check(j,t)) cnt++;
		if(cnt + 1 <= r) cout << "1\n";
		else cout << "0\n";
	}
	return;
}

signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c; cin >> c;
	solve_eas();
	return 0;
}
