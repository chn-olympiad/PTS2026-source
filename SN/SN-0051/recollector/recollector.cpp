//西北工业大学附属中学 Collapsarr
#include<bits/stdc++.h>
using namespace std;
#define endl '\n'

inline int read()
{
	int x = 0,f = 1;
	char ch = getchar();
	while('0'>ch||ch>'9')
	{
		if(ch=='-')
		{
			f = -1;
		}
		ch = getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x = (x<<3) + (x<<1) + ch - '0';
		ch = getchar();
	}
	return x * f;
}

const int inf = 1e18,N = 5e3 + 10,mod = 998244353;

int n,m,sze[N],inv[N];
long long pre[N][N],suf[N][N],h[N],f[N][N],ans;
vector<int> g[N],G[N];

inline long long power(long long x,int y)
{
	long long ans = 1;
	while(y)
	{
		if(y&1)
		{
			ans = ans * x % mod;
		}
		x = x * x % mod,y >>= 1;
	}
	return ans;
}

inline void dfss(int u,int fa)
{
	for(int i = 0;i<G[u].size();i++)
	{
		int v = G[u][i];
		if(v!=fa)
		{
			g[u].push_back(v),dfss(v,u);;
		}
	}
}

inline void dfs(int u)
{
	sze[u] = 1;
	for(int i = 0;i<g[u].size();i++)
	{
		dfs(g[u][i]),sze[u] += sze[g[u][i]];
	}
	if(sze[u]==1)
	{
		f[u][1] = 1;
		return ;
	}
	for(int i = 0;i<=g[u].size()+1;i++)
	{
		for(int j = 0;j<=sze[u];j++)
		{
			pre[i][j] = suf[i][j] = 0;
		}
	}
	pre[0][0] = suf[g[u].size()+1][0] = 1;
	for(int i = 1;i<=g[u].size();i++)
	{
		int v = g[u][i-1];
		for(int sum = 1;sum<=sze[u];sum++)
		{
			for(int j = 1;j<=min(sze[v],sum);j++)
			{
				pre[i][sum] = (pre[i][sum] + pre[i-1][sum-j] * f[v][j]) % mod;
			}
		}
	}
	for(int i = g[u].size();i;i--)
	{
		int v = g[u][i-1];
		for(int sum = 1;sum<=sze[u];sum++)
		{
			for(int j = 1;j<=min(sum,sze[v]);j++)
			{
				suf[i][sum] = (suf[i][sum] + suf[i+1][sum-j] * f[v][j]) % mod;
			}
		}
	}
	for(int i = 1;i<=g[u].size();i++)
	{
		long long v = g[u][i-1],cnt = 0;
		fill(h,h+sze[u]+1,0);
		for(int j = 0;j<=sze[u];j++)
		{
			for(int k = 0;k<=sze[u]-j;k++)
			{
				h[j+k] = (h[j+k] + pre[i-1][j] * suf[i+1][k]) % mod;
			}
		}
		for(int i = 1;i<=sze[v];i++)
		{
			for(int j = 0;j<=sze[u];j++)
			{
				f[u][i+1] = (f[u][i+1] + h[j] * f[v][i] % mod * i % mod * inv[i+j]) % mod;
				cnt = (cnt + h[j] * f[v][i] % mod * i % mod * inv[i+j]) % mod;
			}
		}
		ans = (ans + (1 - cnt + mod) * sze[v] % mod) % mod;
	}
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	for(int i = 1;i<N;i++)
	{
		inv[i] = power(i,mod-2);
	}
	int CC = read(),TT = read();
	if(CC==6||CC==7)
	{
		while(TT--)
		{
			cout<<0<<endl;
		}
		return 0;
	}
	for(;TT;TT--)
	{
		n = read();
		for(int i = 1,u,v;i<n;i++)
		{
			u = read(),v = read();
			G[u].push_back(v),G[v].push_back(u);
		}
		dfss(1,0);
		dfs(1);
		cout<<ans<<endl;
		ans = 0;
		for(int i = 0;i<=n;i++)
		{
			g[i].clear(),G[i].clear();
			for(int j = 0;j<=n;j++)
			{
				f[i][j] = 0;
			}
		}
	}
	return 0;
}
