#include <bits/stdc++.h>
#define int unsigned long long
using namespace std;
const int N = 5e3 + 7, md = 998244353;
int c, tw, n, p[N][N], dp[N], dp2[N][N], ndp[N], tst[N], qwq[N], t[N][N], x[N], sz[N], len[N], ans, son[N], S;
vector<int> vt[N], ank;
int inv[N];
int qpow(int a, int b)
{
	int ans = 1;
	for (; b; b >>= 1, a = a * a % md)
		if (b & 1)
			ans = ans * a % md;
	return ans;
}
void gt(int u, int fa)
{
	sz[u] = len[u] = 1; son[u] = 0;
	for (int v : vt[u])
	{
		if (v == fa)
			continue;
		gt(v, u);
		sz[u] += sz[v];
		len[u] = max(len[u], len[v] + 1);
		if (sz[v] > sz[son[u]])
			son[u] = v;
	}
	if (!son[u])
	{
		p[u][1] = 1;
		return;
	}
	int mxsz = 1, lensz = 0;
	dp[0] = 1;
	ank.clear();
	for (int v : vt[u])
	{
		if (v == fa)
			continue;
		for (int j = 0; j <= lensz; j++)
			for (int k = 1; k <= len[v]; k++)
				(x[j + k] += dp[j] * p[v][k] % md) %= md, 
				(qwq[j + k] += tst[j] * p[v][k] % md + dp[j] * p[v][k] % md * k % md * (sz[u] - 1 - sz[v]) % md) %= md;
		mxsz = max(mxsz, len[v] + 1);
		lensz += len[v];
		for (int j = 0; j <= lensz; j++)
			dp[j] = x[j], x[j] = 0, tst[j] = qwq[j], qwq[j] = 0;
	}
	for (int j = 0; j <= lensz; j++)
		(ans += tst[j] * inv[j] % md) %= md, dp[j] = tst[j] = 0;
	mxsz = 1, lensz = 0;
	dp[0] = 1;
	for (int v : vt[u])
	{
		if (v == fa)
			continue;
		for (int i = 1; i <= mxsz; i++)
			for (int j = 0; j <= lensz; j++)
				for (int k = 1; k <= len[v]; k++)
					(t[i][j + k] += dp2[i][j] * p[v][k] % md) %= md;
		for (int j = 0; j <= lensz; j++)
			for (int k = 1; k <= len[v]; k++)
			{
				(x[j + k] += dp[j] * p[v][k] % md) %= md;
				if (len[v] <= S)
					(t[k + 1][j + k] += dp[j] * p[v][k] % md) %= md;
			}
		if (len[v] <= S)
			mxsz = max(mxsz, len[v] + 1);
		lensz += len[v];
		for (int i = 1; i <= mxsz; i++)
			for (int j = 0; j <= lensz; j++)
				dp2[i][j] = t[i][j], t[i][j] = 0;
		for (int j = 0; j <= lensz; j++)
			dp[j] = x[j], x[j] = 0;
	}
	for (int i = 1; i <= mxsz; i++)
		for (int j = 0; j <= lensz; j++)
			(p[u][i] += (i - 1) * dp2[i][j] % md * inv[j] % md) %= md, dp2[i][j] = 0;
	for (int j = 0; j <= lensz; j++)
		dp[j] = tst[j] = 0;
	mxsz = 1, lensz = 0;
	dp[0] = 1;
	for (int v : vt[u])
	{
		if (v == fa)
			continue;
		if (len[v] > S)
		{
			ank.push_back(v);
			continue;
		}
		for (int j = 0; j <= lensz; j++)
			for (int k = 1; k <= len[v]; k++)
				(x[j + k] += dp[j] * p[v][k] % md) %= md;
		mxsz = max(mxsz, len[v] + 1);
		lensz += len[v];
		for (int j = 0; j <= lensz; j++)
			dp[j] = x[j], x[j] = 0;
	}
	for (int mv : ank)
	{
		int lensz2 = lensz;
		for (int i = 0; i <= lensz; i++)
			ndp[i] = dp[i];
		for (int v : ank)
		{
			if (v == mv)
				continue;
			for (int j = 0; j <= lensz2; j++)
				for (int k = 1; k <= len[v]; k++)
					(x[j + k] += ndp[j] * p[v][k] % md) %= md;
			lensz2 += len[v];
			for (int j = 0; j <= lensz2; j++)
				ndp[j] = x[j], x[j] = 0;
		}
		for (int j = 0; j <= lensz2; j++)
			for (int k = 1; k <= len[mv]; k++)
				(p[u][k + 1] += k * ndp[j] % md * p[mv][k] % md * inv[j + k]) %= md;
	}
	for (int i = 0; i <= lensz; i++)
		dp[i] = 0;
} 
signed main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(), cout.tie();
	cin >> c >> tw;
	for (int i = 1; i < N; i++)
		inv[i] = qpow(i, md - 2);
	S = 30;
	while (tw--)
	{
		cin >> n;
		for (int i = 1; i <= n; i++)
			vt[i].clear();
		for (int i = 1, u, v; i < n; i++)
			cin >> u >> v, vt[u].push_back(v), vt[v].push_back(u);
		memset(p, 0, sizeof p);
		ans = 0;
		gt(1, 0);
		cout << ans << "\n";
	}
}
/*
n^2sqrt(3, n)
*/
