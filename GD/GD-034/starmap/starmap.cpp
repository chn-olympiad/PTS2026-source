#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

constexpr int N = 505;

array<array<bool, N>, N> G, ansG;
array<bool, N> vis;
array<int, N> nxt, instk;

mt19937_64 rnd(81872367);

int cid, n;

void init(int c, int t)
{
	cid = c;
}

inline int rd(int l, int r)
{
	uniform_int_distribution<int> rg(l, r);
	return rg(rnd);
}

inline double rds(double l, double r)
{
	uniform_real_distribution<double> rg(l, r);
	return rg(rnd);
}

array<array<int, N>, N> ra;

vector<int> ep;

inline void dfs(int u)
{
	int totc = 0;
	for (int a = 0; a <= n; a++)
	{
		for (int b = 0; b <= n; b++) totc += G[a][b];
	}
	vis[u] = 1;
	for (int j = 0; j <= n; j++)
	{
		if (G[u][j])
		{
			G[u][j] = G[j][u] = 0;
			dfs(j);
		}
	}
	ep.emplace_back(u);
}

inline void construct_circle(vector<int> v)
{
	if (v.size() <= 2) return;
	if (v.size() == 3)
	{
		invert(v);
		return;
	}
	int x = v.back(), a = v[0], b = v[v.size() - 2];
	v.pop_back();
	construct_circle(v);
	vector<int> dd;
	dd.emplace_back(a), dd.emplace_back(b), dd.emplace_back(x);
	invert(dd);
}

inline int calc()
{
	int c = 0;
	for (int i = 1; i <= n; i++)
	{
		for (int j = i + 1; j <= n; j++) c += G[i][j];
	}
	return c;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
	::n = n;
	if (k == 3)
	{
		for (int i = 0; i <= n; i++) vis[i] = 0, G[i].fill(0);
		for (int i = 1; i <= n; i++)
		{
			for (int j = 1; j <= n; j++)
			{
				G[i][j] = (i != j);
			}
		}
		for (int i = 0; i < m; i++) G[u[i]][v[i]] = G[v[i]][u[i]] = 0; 
		int c = 0;
		for (int i = 1; i <= n; i++)
		{
			int d = 0;
			for (int j = 1; j <= n; j++) d += G[i][j];
			c += (d % 2 != 0);
			if (d & 1) G[0][i] = G[i][0] = 1;
			//cerr << d << " ";
		}
		//cerr << "\n";
		//int a, b;
		//iff >> a >> b;
		//cerr << "k: " << k << "\n";
		//cerr << "m: " << n * (n - 1) / 2 - m << "\n";
		//cerr << "ne: " << n * (n - 1) / 2 - a << "\n\n";
		c /= 2;
		report(n * (n - 1) / 2 - c);
		nxt.fill(0), instk.fill(0);
		for (int i = 0; i <= n; i++)
		{
			if (!vis[i])
			{
				vector<int>().swap(ep);
				dfs(i);
				reverse(ep.begin(), ep.end());
				if (ep.size() == 1) continue;
				//for (auto &x : ep) cerr << x << " ";
				//cerr << "\n";
				//return;
				int now = ep[0];
				instk[now] = 1;
				for (int j = 1; j < ep.size(); j++)
				{
					int pos = ep[j];
					if (instk[pos])
					{
						// pos to now
						vector<int> vv;
						int ss = pos;
						while (ss != now) 
						{
							if (ss) vv.emplace_back(ss);
							ss = nxt[ss];
						}
						if (now) vv.emplace_back(now);
						construct_circle(vv);
						//for (auto &x : vv) cerr << x << " ";
						//cerr << "\n";
						for (auto &x : vv) instk[x] = 0;
						now = pos;
						instk[now] = 1;
					}
					else
					{
						nxt[now] = pos;
						now = pos;
						instk[now] = 1;
					}
				}
			}
		}
	}
	else if (n <= 18)
	{
		for (int i = 0; i <= n; i++) G[i].fill(0), ansG[i].fill(0);
		for (int i = 0; i < m; i++)
		{
			G[u[i]][v[i]] = ansG[u[i]][v[i]] = G[v[i]][u[i]] = ansG[v[i]][u[i]] = 1;
		}
		vector<vector<int>> fans, nowans;
		int ans = m, rans = m;
		vector<int> allv;
		for (int i = 0; i < (1 << n); i++)
		{
			if (__builtin_popcount(i) == k) allv.emplace_back(i);
		}
		for (int c = 1; c <= 500; c++)
		{
			nowans = fans, rans = ans;
			for (int i = 0; i <= n; i++)
			{
				for (int j = 0; j <= n; j++) G[i][j] = ansG[i][j];
			}
			for (double T = 1000; T > 1e-7; T *= 0.98)
			{
				int S = allv[rd(0, (int)allv.size() - 1)];
				vector<int> os;
				for (int x = 1; x <= n; x++)
				{
					if (!((S >> (x - 1)) & 1)) continue;
					os.emplace_back(x);
					for (int y = x + 1; y <= n; y++)
					{
						if ((S >> (y - 1)) & 1) G[x][y] ^= 1, G[y][x] ^= 1;
					}
				}
				nowans.emplace_back(os);
				int dd = calc(), dt = ans - dd;
				rans = dd;
				if (dd > ans)
				{
					ans = dd, fans = nowans;
					for (int i = 0; i <= n; i++)
					{
						for (int j = 0; j <= n; j++) ansG[i][j] = G[i][j];
					}
				}
				else if (rds(0, 1) > exp(-dt / T))
				{
					nowans.pop_back();
					for (auto &a : os)
					{
						for (auto &b : os) G[a][b] ^= 1;
					}
				}
			}
		}
		report(ans);
		if (fans.size() <= p)
		{
			for (auto &a : fans) invert(a);
		}
	}
}
