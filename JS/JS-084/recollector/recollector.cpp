#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int mod = 998244353;
int ksm(int a,int b)
{
	int ret = 1;
	while(b)
	{
		if(b & 1)
			ret = (ll)ret * a % mod;
		a = (ll)a * a % mod,b >>= 1;
	}
	return ret;
}
int dv[5005];
void init()
{
	for(int i = 1;i <= 5001;i++)
		dv[i] = ksm(i,mod - 2);
}
int n,dp[5005][5005],sz[5005],ml[5005],g1[5005],h1[5005],g2[5005],h2[5005],g3[5005],ans;
vector<int> e[5005];
void dfs(int u,int f)
{
	ml[u] = sz[u] = 1;
	for(auto v : e[u])
	{
		if(v == f) continue;
		dfs(v,u);
		ml[u] = max(ml[u],ml[v] + 1);
		sz[u] += sz[v];
	}
	if(sz[u] == 1)
	{
		dp[u][1] = 1;
		return;
	}
	for(auto w : e[u])
	{
		if(w == f) continue;
		for(int i = 0;i <= sz[u];i++)
			g1[i] = 0;
		int suml = 0;
		g1[0] = 1;
		for(auto v : e[u])
		{
			if(v == f || v == w) continue;
			for(int i = 1;i <= suml + ml[v];i++)
				h1[i] = 0;
			for(int i = 1;i <= ml[v];i++)
				for(int j = 0;j <= suml;j++)
					h1[i + j] = (h1[i + j] + (ll)g1[j] * dp[v][i]) % mod;
			suml += ml[v];
			for(int i = 0;i <= suml;i++)
				g1[i] = h1[i];
		}
		for(int i = 1;i <= ml[w];i++)
			for(int j = 0;j <= suml;j++)
			{
				int tmp = (ll)dp[w][i] * g1[j] % mod * (i) % mod * dv[i + j] % mod;
			//cerr<<u<<w<<i<<j<<g1[j]<<" "<<tmp<<endl;
				dp[u][i + 1] = (tmp + dp[u][i + 1]) % mod;
				ans = (ans + (ll)tmp * (sz[u] - sz[w] - 1)) % mod;
			}
	}
	//	for(int j = 1;j <= ml[u];j++)
	//		cerr<<u<<j<<" "<<dp[u][j]<<endl;
}
void solve()
{
	scanf("%d",&n);
	for(int i = 1;i <= n;i++)
		e[i].clear();
	memset(dp,0,sizeof dp);
	ans = 0;
	for(int i = 1;i < n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		e[u].push_back(v),e[v].push_back(u);
	}
	dfs(1,0);
	printf("%d\n",ans);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	int C,T;
	scanf("%d%d",&C,&T);
	while(T--)
		solve();
	return 0;
}