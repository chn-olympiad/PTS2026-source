#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 5010;
const ll mod = 998244353;
ll f[N][N], ans;
ll g[N][N], h[N][N], inv[N];
int w[N];
vector<int>e[N];
int siz[N], n;
void ma(ll &x, ll y)
{
	x = (x + y) % mod;
}
void dfs(int now, int fa)
{
	siz[now] = 1;
	vector<int>p = {0};
	for(int to : e[now])
		if(to != fa)
		{
			dfs(to, now);
			p.push_back(to);
			siz[now] += siz[to];
		}
	if(p.size() == 1)
	{
		f[now][1] = 1;
		return;
	}
	w[0] = 0;
	g[0][0] = 1;
	h[0][0] = 0;
	for(int i = 1; i < p.size(); i++)
	{
		for(int j = 0; j <= w[i - 1] + siz[p[i]]; j++)h[i][j] = g[i][j] = 0;
		for(int j = 0; j <= w[i - 1]; j++)
			for(int k = 1; k <= siz[p[i]]; k++)
				ma(g[i][j + k], g[i - 1][j] * f[p[i]][k]);
		w[i] = w[i - 1] + siz[p[i]];
	}
	ma(ans, siz[now] - 1);
	for(int i = 1; i <= w[p.size() - 1]; i++)h[p.size() - 1][i] = inv[i];
	for(int i = p.size() - 1; i; i--)
	{
		for(int k = 1; k <= siz[p[i]]; k++)
			for(int j = k; j <= w[i] && j - k <= w[i - 1]; j++)
			{
				ma(ans, mod - h[i][j] * siz[p[i]] % mod * g[i - 1][j - k] % mod * k % mod * f[p[i]][k] % mod);
				ma(f[now][k + 1], h[i][j] * g[i - 1][j - k] % mod * k % mod * f[p[i]][k] % mod);
				ma(h[i - 1][j - k], h[i][j] * f[p[i]][k]);
			}
	}
}
void slove()
{
	memset(f, 0, sizeof f);
	scanf("%d", &n);
	for(int i = 1; i <= n; i++)e[i].clear();
	for(int i = 1; i < n; i++)
	{
		int u, v;
		scanf("%d%d", &u, &v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	ans = 0;
	dfs(1, 0);
	printf("%lld\n", ans);
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	inv[0] = inv[1] = 1;
	for(int i = 2; i < N; i++)inv[i] = inv[mod % i] * (mod - mod / i) % mod;
	int c, t;
	scanf("%d%d", &c, &t);
	while(t--)slove();
	return 0;
}
