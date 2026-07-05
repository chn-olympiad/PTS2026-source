#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5005, mod = 998244353;
int c, T, n;
int sz[N], E[N];
int dp[N][N], ans;
vector <int> edge[N];

int qpow(int a, int b)
{
	int r = 1;
	
	while(b)
	{
		if(b & 1) r = r * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	
	return r;
}

void dfs(int u, int fa)
{
	int id, i, sum = 0;
	sz[u] = 1;
	
	if(edge[u].size() == 1 && fa != -1)
	{
		E[u] = dp[u][1] = 1;
		return;
	}

	for(id = 0; id < edge[u].size(); id++)
	{
		int v = edge[u][id];
		if(v == fa) continue;
		dfs(v, u);
		sz[u] += sz[v];
		sum = (sum + E[v]) % mod;
	}
	
	for(id = 0; id < edge[u].size(); id++)
	{
		int v = edge[u][id];
		if(v == fa) continue;
		int tmp = (sum - E[v] + mod) % mod, P = 0;
		
		for(i = 1; i <= n; i++)
		{
			int curp = dp[v][i] * (i * qpow(i + tmp, mod - 2) % mod) % mod;
			P = (P + curp) % mod;
			dp[u][i + 1] = (dp[u][i + 1] + curp) % mod;
		}
		
		ans = (ans + (1 - P + mod) * sz[v]) % mod;
	}
	
	for(i = 1; i <= n; i++)
		E[u] = (E[u] + i * dp[u][i]) % mod;
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	int i, j, u, v;
	cin >> c >> T;
	
	while(T--)
	{
		cin >> n;
		ans = 0;
		
		for(i = 1; i <= n; i++)
		{
			edge[i].clear();
			E[i] = sz[i] = 0;
			for(j = 1; j <= n; j++) dp[i][j] = 0;
		}
		
		for(i = 1; i < n; i++)
		{
			cin >> u >> v;
			edge[u].push_back(v);
			edge[v].push_back(u);
		}
	
		dfs(1, -1);
		cout << ans << "\n";
	}
	return 0;
}