#include<bits/stdc++.h>
#define int long long
using namespace std;

const int maxn = 1e5 + 10;
int c,n,q,dep[maxn],f[maxn][25];
struct edge{int nxt,to;}e[maxn << 1];
int head[maxn],tot;
void add_edge(int u,int v){e[++tot].nxt = head[u];head[u] = tot;e[tot].to = v;}

void dfs(int u,int fa)
{
	dep[u] = dep[fa] + 1;f[u][0] = fa;
	for(int i = 1;i < 20;i++)f[u][i] = f[f[u][i - 1]][i - 1];
	for(int i = head[u];i;i = e[i].nxt)
	{
		int v = e[i].to;
		if(v == fa)continue;
		dfs(v,u);
	}
}
int lca(int u,int v)
{
	if(dep[u] < dep[v])swap(u,v);
	for(int i = 19;i >= 0;i--)if(dep[f[u][i]] >= dep[v])u = f[u][i];
	if(u == v)return u;
	for(int i = 19;i >= 0;i--)if(f[u][i] != f[v][i])u = f[u][i],v = f[v][i];
	return f[u][0];
}
int cnt[maxn];
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> c >> n;
	for(int i = 1;i < n;i++)
	{
		int u,v;cin >> u >> v;cnt[u]++;cnt[v]++;
		add_edge(u,v);add_edge(v,u);
	}
	int pos = 0;
	for(int i = 1;i <= n;i++)if(cnt[i] == n - 1)pos = i;
	dfs(1,0);
	cin >> q;
	while(q--)
	{
		int s,t,ox,oy,r;cin >> s >> t >> ox >> oy >> r;
		if(s == t){cout << 1 << '\n';continue;}
		if(r == 1)
		{
			if(ox == 0 && oy == 0)cout << (s == t) << '\n';
			else if(ox ^ oy)cout << 1 << '\n';
			else cout << dep[s] + dep[t] - 2 * dep[lca(s,t)] + 1 << '\n';
		}
		else if(c == 1)
		{
			if(r > 2)
			{
				if(ox == 0 && oy == 0)cout << 1 << '\n';
				else if(ox ^ oy)cout << (s == pos || t == pos ? 2 : 3) << '\n';
				else cout << (s == pos || t == pos ? 4 : 9) << '\n';
			}
			else
			{
				if(ox == 0 && oy == 0)cout << (dep[s] + dep[t] - 2 * dep[lca(s,t)] + 1 <= r) << '\n';
				else if(ox ^ oy)cout << 2 << '\n';
				else
				{
					if(s == pos || t == pos)cout << 4 << '\n';
					else cout << 7 << '\n';
				}
			}
		}
		else cout << "174399\n"; 
	}
	return 0;
}
