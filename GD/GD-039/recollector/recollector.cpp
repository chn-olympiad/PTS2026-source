#include<iostream>
#include<vector>
#include<cstring>
using namespace std;

const long long mod = 998244353;
int h[5010];
int siz[5010];
int fa[5010];
int inv[10010];
long long ans;
vector<int> G[5010];
vector<int> G2[5010];
int c, T, n;

int f[5010][5010];
int Fl[5010][5010];
int Fr[5010][5010];
int F[5010];
int suml[5010];
int sumr[5010];

int ksm(int a, int b)
{
	int res = 1;
	while(b)
	{
		if(b & 1) res = 1LL * res * a % mod;
		a = 1LL * a * a % mod; 
		b >>= 1;
	}
	return res;
}

void dfs(int u)
{
	siz[u] = 1;
	h[u] = 1;
	for(int v : G2[u])
	{
		if(v == fa[u]) continue;
		fa[v] = u; 
		dfs(v);
		h[u] = max(h[u], h[v] + 1);
		siz[u] += siz[v];
		G[u].push_back(v);
	}
}

void dfs2(int u)
{
	int m = G[u].size(); 
	if(!m)
	{
		f[u][1] = 1;
		return;
	}
	for(int v : G[u]) dfs2(v);
	
	Fl[0][0] = Fr[m + 1][0] = 1; 
	suml[0] = sumr[m + 1] = 0;
	for(int i = 1; i <= m; i++)
	{
		int v = G[u][i - 1];
		suml[i] = suml[i - 1] + h[v];
		for(int j = suml[i]; j >= 0; j--)
		{
			Fl[i][j] = 0;
			int tmp = min(h[v], j);
			for(int k = j - suml[i - 1]; k <= tmp; k++)
			{
				Fl[i][j] = (Fl[i][j] + 1LL * Fl[i - 1][j - k] * f[v][k]) % mod;
			}
		}
	}
	for(int i = m; i >= 1; i--)
	{
		int v = G[u][i - 1];
		sumr[i] = sumr[i + 1] + h[v];
		for(int j = sumr[i]; j >= 0; j--)
		{
			Fr[i][j] = 0;
			int tmp = min(h[v], j);
			for(int k = j - sumr[i + 1]; k <= tmp; k++)
			{
				Fr[i][j] = (Fr[i][j] + 1LL * Fr[i + 1][j - k] * f[v][k]) % mod;
			}
		}
	}
	
	for(int i = 1; i <= m; i++)
	{
		int v = G[u][i - 1];
		
		for(int j = 0; j <= suml[i - 1] + sumr[i + 1]; j++) F[j] = 0;
		for(int j = 0; j <= suml[i - 1]; j++)
		{
			for(int k = 0; k <= sumr[i + 1]; k++)
			{
				F[j + k] = (F[j + k] + 1LL * Fl[i - 1][j] * Fr[i + 1][k]) % mod;
			}
		}
		
		long long sum = 0;
		for(int j = 0; j <= suml[i - 1] + sumr[i + 1]; j++)
		{
			for(int k = 1; k <= h[v]; k++)
			{
				long long res = 1LL * F[j] * k % mod * inv[j + k] % mod * f[v][k] % mod;
				f[u][k + 1] = (f[u][k + 1] + res) % mod;
				sum = (sum + res) % mod;
			}
		}
		ans = (ans + 1LL * (1 - sum) * siz[v] % mod) % mod;
	}
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%d%d", &c, &T);
	for(int i = 1; i <= 10000; i++) inv[i] = ksm(i, mod - 2);
	while(T--)
	{
		scanf("%d", &n);
		for(int i = 2; i <= n; i++)
		{
			int u, v;
			scanf("%d%d", &u, &v);
			G2[u].push_back(v);
			G2[v].push_back(u);
		}
		
		dfs(1);
		dfs2(1);
		
		printf("%lld\n", (ans % mod + mod) % mod);
		
		ans = 0;
		memset(f, 0, sizeof f);
		memset(F, 0, sizeof F);
		memset(Fl, 0, sizeof Fl);
		memset(Fr, 0, sizeof Fr);
		for(int i = 1; i <= n; i++) G[i].clear();
		for(int i = 1; i <= n; i++) G2[i].clear();
	}
	return 0;
}
