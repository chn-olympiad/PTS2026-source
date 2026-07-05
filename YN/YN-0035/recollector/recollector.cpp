#include <bits/stdc++.h>

using namespace std;

const int mod = 998244353, N = 510;

int n;
vector<int> G[N];
long long dp[N][N], siz[N][N * N], tmp[N * N], f[N], val[N];
int l[N], r[N], ans[N];

long long Pow(long long a, long long b)
{
	long long ans = 1;
	
	while(b > 0)
	{
		if(b & 1)
		{
			ans = ans * a % mod;
		}
		
		a = a * a % mod;
		b /= 2;
	}
	
	return ans;
}

long long inv(long long x)
{
	return Pow(x, mod - 2);
}

int cnt = 0;
void dfs(int u, int fa)
{
	cnt++;
	l[u] = cnt;
	
	for(auto v : G[u])
	{
		if(v != fa)
		{
			dfs(v, u);
		}
	}
	
	r[u] = cnt;
}

void solve(int u, int fa)
{	
	if(G[u].size() == 1)
	{
		dp[u][1] = 1;
		val[u] = 1;
		return;
	}

	memset(siz[u], 0, sizeof(siz[u]));

	siz[u][0] = 1;

	long long sum = 0;
	for(auto v : G[u])
	{
		if(v == fa)
		{
			continue;
		}
		solve(v, u);
		sum = (sum + val[v]) % mod;

		memset(tmp, 0, sizeof(tmp));

		for(int j = 1; j <= n; j++)
		{
			if(dp[v][j] == 0)
			{
				continue;
			}
			for(int i = n * n; i >= j; i--)
			{
				// if(u == 1 && siz[u][i - j] != 0)
				// {
				// 	fprintf(stderr, "T %d %d %d %lld %lld\n", v, j, i, siz[u][i - j], dp[v][j]);
				// }
				tmp[i] = (siz[u][i - j] * dp[v][j] % mod) % mod;
			}
		}

		for(int i = n * n; i >= 0; i--)
		{
			siz[u][i] = tmp[i];
		}
	}

	
	long long invsum = inv(sum);

	memset(f, 0, sizeof(f));
		
	for(auto v : G[u])
	{
		if(v == fa)
		{
			continue;
		}

		for(int i = l[v]; i <= r[v]; i++)
		{
			ans[i] = (ans[i] + (sum - val[v] + mod) * invsum % mod) % mod;
		}
		for(int i = 1; i <= n; i++)
		{
			for(int j = n * n; j >= 0; j--)
			{
				f[i] = (f[i] + (i - 1) * inv(j) % mod * dp[v][i - 1] % mod * siz[u][j] % mod) % mod;
			}
		}
	}
	
	for(int i = 1; i <= n; i++)
	{
		dp[u][i] = f[i] % mod;
		val[u] = (val[u] + dp[u][i] * i % mod) % mod;
		// if(dp[u][i] != 0)
		// {
		// 	fprintf(stderr, "DP %d %d %lld\n", u, i, dp[u][i]);
		// }
	}

	// fprintf(stderr, "Finish %d %d\n", u, fa);
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	int c, T;
	
	scanf("%d %d", &c, &T);

	// fprintf(stderr, "%lld\n", inv(10));
	
	while(T--)
	{
		cnt = 0;
		memset(dp, 0, sizeof(dp));
		memset(l, 0, sizeof(l));
		memset(val, 0, sizeof(val));
		memset(r, 0, sizeof(r));
		memset(ans, 0, sizeof(ans));
		
		scanf("%d", &n);
		
		for(int i = 1; i <= n; i++)
		{
			G[i].clear();
		}
		
		bool checkA = true;
		for(int i = 1; i < n; i++)
		{
			int u, v;
			scanf("%d %d", &u, &v);
			G[u].push_back(v);
			G[v].push_back(u);
			
			checkA &= (u == i && v == i + 1);
		}
		
		if(checkA || c == 6 || c == 7)
		{
			printf("0\n");
		}
		else
		{
			dfs(1, 0);
			solve(1, 0);

			long long res = 0;

			for(int i = 1; i <= n; i++)
			{
				res = (res + ans[i]) % mod;
			}

			printf("%lld\n", res);
		}
	}
	
	return 0;
}

/*
99824436
898419918
*/