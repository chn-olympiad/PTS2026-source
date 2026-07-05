#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353;

int qsm(int aaa, int bbb)
{
	int ans = 1;
	for (; bbb; bbb >>= 1)
	{
		if (bbb & 1)
		{
			ans = ans * aaa % mod;
		}
		aaa = aaa * aaa % mod;
	}
	return ans;
}

int ccc, ttt, n, kk, h[10005], a[5005], b[5005];
int ji[1505][1505], ss[1505][1505], jj[1505][1505];
int sl[5005], sr[5005], ll[5005], rr[5005], ds[5005];

struct node
{
	int u, v, nxt;
} d[10005];

void cun(int aa, int bb)
{
	d[++kk].u = aa, d[kk].v = bb;
	d[kk].nxt = h[aa], h[aa] = kk;
}

void dfs(int u, int fa)
{
	ds[u] = 1;
	bool cnt = 0;
	for (int i = h[u], v; i; i = d[i].nxt)
	{
		v = d[i].v;
		if (v == fa)
		{
			continue;
		}
		cnt = 1;
		dfs(v, u);
		ds[u] += ds[v];
	}
	if (cnt == 0)
	{
		ji[u][1] = 1;
		ll[u] = rr[u] = ds[u] = 1;
		return;
	}
	ll[u] = 1e9, rr[u] = 0;
	for (int i1 = h[u], i, lll, v1, v, j, k, sum, fl, fr; i1; i1 = d[i1].nxt)
	{
		v1 = d[i1].v;
		if (v1 == fa)
		{
			continue;
		}
		fl = fr = 0;
		ss[v1][0] = 1;
		for (i = h[u]; i; i = d[i].nxt)
		{
			v = d[i].v;
			if (v == fa || v == v1)
			{
				continue;
			}
			for (j = fr + rr[v]; j >= fl + ll[v]; j--)
			{
				sum = 0;
				for (k = ll[v]; k <= rr[v] && j - k >= fl; k++)
				{
					sum += ji[v][k] * ss[v1][j - k] % mod;
					sum %= mod;
				}
				ss[v1][j] = sum;
			}
			fr += rr[v];
			fl += ll[v];
		}
		for (i = fl; i <= fr; i++)
		{
			for (j = ll[v1]; j <= rr[v1]; j++)
			{
				lll = ss[v1][i] * ji[v1][j] % mod * j % mod * qsm(i + j, mod - 2) % mod;
				jj[u][v1] = (jj[u][v1] + lll) % mod;
				ji[u][j + 1] = (ji[u][j + 1] + lll) % mod;
			}
		}
		ll[u] = min(ll[u], ll[v1] + 1);
		rr[u] = max(rr[u], rr[v1] + 1);
	}
	return;
}

signed main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%lld%lld", &ccc, &ttt);
	while (ttt--)
	{
		memset(h, 0, sizeof(h));
		memset(jj, 0, sizeof(jj));
		memset(ji, 0, sizeof(ji));
		memset(ss, 0, sizeof(ss));
		memset(ll, 0, sizeof(ll));
		memset(rr, 0, sizeof(rr));
		kk = 0;
		scanf("%lld", &n);
		for (int i = 1; i < n; i++)
		{
			scanf("%lld%lld", &a[i], &b[i]);
			cun(a[i], b[i]);
			cun(b[i], a[i]);
		}
		dfs(1, 0);
		int ans = 0;
		for (int i = 1; i < n; i++)
		{
			if (jj[a[i]][b[i]] != 0)
			{
				ans += (mod + 1 - jj[a[i]][b[i]]) * ds[b[i]] % mod;
			}
			else
			{
				ans += (mod + 1 - jj[b[i]][a[i]]) * ds[a[i]] % mod;
			}
			ans %= mod;
		}
		printf("%lld\n", ans);
	}
	return 0;
}
