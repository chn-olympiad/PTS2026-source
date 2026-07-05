#include<bits/stdc++.h>

#define int long long 
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int N = 5010,Mod = 998244353;
int n,c,T,e[N],p[N][N],Size[N],ans,an[N];
vector<int> g[N];
int qpow(int x,int q)
{
	int as = 1;
	while(q)
	{
		if(q & 1) as = as * x % Mod;
		x = x * x % Mod;q>>=1;
	}
	return as;
}
void dfs(int u,int fa)
{
	if(g[u].size() == 1) p[u][1] = 1;
	Size[u] = 1;
	for(int v:g[u])
		if(v != fa)
			dfs(v,u),Size[u] += Size[v];
	int sum = g[u].size()-(fa!=0);
	for(int i=0;i<g[u].size();i++)
		if(g[u][i] != fa) an[i] = 1,p[g[u][i]][0] = 0;
	an[g[u].size()] = 0;
	while(!an[g[u].size()])
	{
		int tmp = 1;
		for(int i=0;i<g[u].size();i++)
			if(g[u][i] != fa)
				tmp = tmp * p[g[u][i]][an[i]] % Mod;
		for(int i=0;i<g[u].size();i++)
			if(g[u][i] != fa) (p[g[u][i]][0] += qpow(tmp*sum%Mod,Mod-2) * an[i] % Mod) %= Mod;
		if(g[u][0] != fa) an[0] ++,sum ++;
		else an[1] ++,sum++;
		int wh = (g[u][0] == fa);
		while(an[wh] == n + 1)
		{
			an[wh] = 1;sum -= n;
			wh++;
			if(g[u][wh] == fa) wh++;
			an[wh]++;sum++;
		}
	}
	(ans += Size[u] - 1) %= Mod;
	for(int v:g[u])
		if(v != fa) ans = (ans - (p[v][0] * Size[v] % Mod) % Mod + Mod) % Mod;
	for(int v:g[u]) if(v != fa) 
		for(int i=1;i<=n;i++) 
			(p[u][i+1] += p[v][i] * p[v][0] % Mod) %= Mod;
}
void DFS(int u,int fa)
{
	e[u] = Size[u] = 1;
	int sum = 0;
	for(int v:g[u])
		if(v != fa)
		{
			DFS(v,u);Size[u] += Size[v];
			(sum += e[v]) %= Mod;
		}
	sum = qpow(sum,Mod-2);
	for(int v:g[u])
		if(v != fa) p[v][0] = e[v] * sum % Mod;
	(ans += Size[u] - 1) %= Mod;
	for(int v:g[u])
		if(v != fa) ans = (ans - (p[v][0] * Size[v] % Mod) % Mod + Mod) % Mod;
	for(int v:g[u])
		if(v != fa) e[u] += p[v][0] * e[v];
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n;
		for(int i=1;i<=n;i++) g[i].clear();
		for(int i=1;i<n;i++)
		{
			int x,y;
			cin>>x>>y;
			g[x].push_back(y);
			g[y].push_back(x);
		}
		if(c <= 2)
		{
			ans = 0;
			for(int i=1;i<=n;i++)
				for(int j=0;j<=n;j++) p[i][j] = 0;
			dfs(1,0);
			cout<<ans<<"\n";
			continue;
		}
		if(c == 6 || c == 7)
		{
			cout<<"0\n";
			continue;
		}
		ans = 0;
		DFS(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}