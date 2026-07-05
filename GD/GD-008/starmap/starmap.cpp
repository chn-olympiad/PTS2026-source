#include "starmap.h"
#include <bits/stdc++.h> 
typedef std::pair<int, int> pii;
#define fi first
#define se second
#define MP std::make_pair

const int MAXN = 505;
void init(int c, int t) 
{
    return;
}
int n, m, K, lim, deg[MAXN];
bool inQ[MAXN];
std::queue<int> q;
std::bitset<MAXN> e[MAXN];
void flip(int x, int y)
{ 
	if (e[x].test(y)) deg[x]--;
	else deg[x]++;
	e[x].flip(y);
	if (e[y].test(x)) deg[y]--;
	else deg[y]++;
	e[y].flip(x); 
}
void init_bitset(const std::vector<int> &_u, const std::vector<int> &_v)
{
	for (int i = 1; i <= n; i++)
	{
		deg[i] = n - 1;
		for (int j = 1; j <= n; j++) if (i != j)
			e[i].set(j);
	}
	for (int i = 0; i < m; i++) 
	{
		int u = _u[i], v = _v[i];
		e[u].set(v, 0), e[v].set(u, 0), deg[u]--, deg[v]--;
	}
}
void subtask3(const std::vector<int> &_u, const std::vector<int> &_v)
{
	init_bitset(_u, _v);
	for (int i = 1; i <= n; i++)
		if (deg[i] >= 2) q.push(i), inQ[i] = true;
	std::vector<std::vector<int> > ans; 
	while (!q.empty())
	{
		int x = q.front();
		for (int y = e[x]._Find_first(), yy = e[x]._Find_next(y); yy <= n; y = e[x]._Find_next(yy), yy = e[x]._Find_next(y))
		{
			flip(x, y), flip(x, yy), flip(y, yy);
			ans.push_back({x, y, yy});
			if (deg[y] >= 2 && !inQ[y]) q.push(y), inQ[y] = true;
			if (deg[yy] >= 2 && !inQ[yy]) q.push(yy), inQ[yy] = true;
		}
		q.pop(), inQ[x] = false;
	}
	int sum = 0;
	for (int i = 1; i <= n; i++) sum += deg[i];
	report(n * (n - 1) / 2 - sum / 2);
	for (std::vector<int> &a : ans) invert(a);
}
int f[1 << 18], ppc[1 << 18];
void starmap(int _n, int _m, int _k, int _p, std::vector<int> _u, std::vector<int> _v) 
{
	n = _n, m = _m, K = _k, lim = _p;
	if (K == 3) return subtask3(_u, _v);
	init_bitset(_u, _v);
	ppc[0] = 0;
	std::vector<int> rec;
	for (int s = 1; s < (1 << n); s++)
	{
		ppc[s] = ppc[s >> 1] + (s & 1);
		if (ppc[s] == K) rec.push_back(s);
	}
	std::vector<std::vector<int> > ans;
	for (; ;)
	{
		memset(f, 0, (1 << n) << 2);
		for (int i = 1; i <= n; i++)
			for (int j = i + 1; j <= n; j++)
				if (e[i].test(j)) f[1 << (i - 1) | 1 << (j - 1)]++;
		for (int i = 0; i < n; i++)
			for (int s = 0; s < (1 << n); s++)
				if (!(s >> i & 1)) f[s | 1 << i] += f[s];
		bool flg = false;
		for (int s : rec) if (f[s] * 2 > K * (K - 1) / 2)
		{
//			int cnt = 0;
//			for (int i = 0; i < n; i++) if (s >> i & 1)
//				for (int j = i + 1; j < n; j++) if (s >> j & 1)
//					cnt += e[i + 1].test(j + 1);
//			if (cnt * 2 <= K * (K - 1) / 2) continue;
			std::vector<int> id;
			for (int i = 0; i < n; i++) if (s >> i & 1)
			{
				id.push_back(i + 1);
				for (int j = i + 1; j < n; j++) if (s >> j & 1)
					flip(i + 1, j + 1);
			}
			ans.push_back(id);
			flg = true; break;
		}
		if (!flg) break;
	}
	int sum = 0;
	for (int i = 1; i <= n; i++) sum += deg[i];
	report(n * (n - 1) / 2 - sum / 2);
	for (std::vector<int> &a : ans) invert(a);
}
