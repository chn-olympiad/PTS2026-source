#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 5005,maxn = 5000;
const ll mod = 998244353;

int kase;

ll inv[N];

int n; vector<int> G[N];

int dep[N],siz[N];
ll f[N][N],g[2][N][N],gnow[N],Ans = 0;
void dfs(int x,int fa)
{
	memset(f[x],0,sizeof(ll) * (dep[x] + 1)); siz[x] = 1; dep[x] = 0;
	if(x != 1 && G[x].size() == 1 && G[x][0] == fa)
	{
		dep[x] = 1; f[x][1] = 1;
		return;
	}
	for(int u : G[x]) if(u != fa) dfs(u,x),dep[x] = max(dep[x],dep[u] + 1),siz[x] += siz[u];
	
	memset(g[0][0],0,sizeof(ll) * (siz[x] + 1)); g[0][0][0] = 1;
	for(int i = 0; i < G[x].size(); i++) if(G[x][i] != fa)
	{
		int u = G[x][i];
		for(int j = 0; j <= siz[x]; j++)
		{
			g[0][i + 1][j] = 0;
			for(int k = min(j,dep[u]); k >= 0; k--)
				g[0][i + 1][j] = (g[0][i + 1][j] + g[0][i][j - k] * f[u][k] % mod) % mod;
		}
	}
	else memcpy(g[0][i + 1],g[0][i],sizeof(ll) * (siz[x] + 1));
	memset(g[1][G[x].size() + 1],0,sizeof(ll) * (siz[x] + 1)); g[1][G[x].size() + 1][0] = 1;
	for(int i = (int)G[x].size() - 1; i >= 0; i--) if(G[x][i] != fa)
	{
		int u = G[x][i];
		for(int j = siz[x]; j >= 0; j--)
		{
			g[1][i + 1][j] = 0;
			for(int k = min(j,dep[u]); k >= 0; k--)
				g[1][i + 1][j] = (g[1][i + 1][j] + g[1][i + 2][j - k] * f[u][k] % mod) % mod;
		}
	}
	else memcpy(g[1][i + 1],g[1][i + 2],sizeof(ll) * (siz[x] + 1));
	
	for(int i = 0; i < G[x].size(); i++) if(G[x][i] != fa)
	{
		int u = G[x][i];
		memset(gnow,0,sizeof(ll) * (siz[x] + 1));
		for(int j = 0; j <= siz[x]; j++)
			for(int k = 0; j + k <= siz[x]; k++)
				gnow[j + k] = (gnow[j + k] + g[0][i][j] * g[1][i + 2][k] % mod) % mod;
		for(ll i = 1; i <= dep[x]; i++)
			for(ll j = 0; j + i <= siz[x]; j++)
				f[x][i] = (f[x][i] + f[u][i - 1] * gnow[j] % mod * (i - 1) % mod * inv[(i - 1) + j] % mod) % mod;
		
		for(ll i = 1; i <= dep[x]; i++)
		{
			ll sum = 0;
			for(ll j = 0; j + i <= siz[x]; j++)
				sum = (sum + gnow[j] % mod * i % mod * inv[i + j] % mod) % mod;
			Ans = (Ans + f[u][i] * (1ll - sum) % mod * siz[u] % mod) % mod;
		}
			
	}
}

inline int read()
{
	int x = 0,f = 1; char c = getchar();
	while(c < '0' || c > '9') f = c == '-'? -1 : f,c = getchar();
	while(c >= '0' && c <= '9') x = x * 10ll + c - '0',c = getchar();
	return x * f;
}

void solve()
{
	n = read();
	for(int i = 1; i <= n; i++) G[i].clear();
	for(int i = 1,u,v; i < n; i++)
		u = read(),v = read(),G[u].push_back(v),G[v].push_back(u);
	
	Ans = 0; dfs(1,0);
	
	printf("%lld\n",(Ans + mod) % mod);
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	inv[1] = 1;
	for(ll i = 2; i <= maxn; i++)
		inv[i] = mod - inv[mod % i] * (mod / i) % mod;
	
	int T; kase = read(),T = read();
	while(T--) solve();
    return 0;
}
