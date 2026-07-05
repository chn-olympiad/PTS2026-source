#include <bitset>
#include <cstdio>
#include <vector>
#include "starmap.h"
int n, m, k, ans, opc, plim, sid, T;
std::bitset<507> g[507];
void init(int ssid, int TT) { sid = ssid, T = TT; }
#define w(u, v) (g[std::min(u, v)].test(std::max(u, v)) ? -1 : 1)
#define invertstate(u, v) (g[std::min(u, v)].test(std::max(u, v)) ? (void)(g[std::min(u, v)].reset(std::max(u, v))) : (void)(g[std::min(u, v)].set(std::max(u, v))))
std::vector<std::vector<int>> sol;
namespace task2
{
	std::vector<int> st;
	inline bool expand()
	{
		if (++opc > plim)
			return false;
		int fins = 0, finw = -1e9;
		for (const int &s : st)
		{
			int sw = 0;
			for (int ii = s, i; ii; ii &= (ii - 1))
				for (int jj = ii & (ii - 1), j; jj; jj &= (jj - 1))
					i = __builtin_ctz(ii), j = __builtin_ctz(jj), sw += w(i + 1, j + 1);
			if (sw > finw)
				fins = s, finw = sw;
		}
		if (finw < 0)
			return false;
		std::vector<int> expandset;
		for (int i = fins; i; i &= (i - 1))
			expandset.push_back(__builtin_ctz(i) + 1);
		sol.push_back(expandset);
		for (int i = 0; i < (int)(expandset.size()); ++i)
			for (int j = i + 1; j < (int)(expandset.size()); ++j)
				invertstate(expandset[i], expandset[j]);
		return ans += finw, true;
	}
	inline void solve()
	{
		st.clear();
		for (int s = 1; s < (1 << n); ++s)
			if (__builtin_popcount(s) == k)
				st.push_back(s);
		while (expand()); report(ans);
		for (std::vector<int> expandset : sol)
			invert(expandset);
	}
}
namespace task3
{
	inline bool expand()
	{
		if (++opc > plim)
			return false;
//		if (!(opc & 255))
//			printf("%d\n", opc), fflush(stdout);
		int pi = 0, pj = 0, pk = 0, finw = -1e9;
		for (int i = 1; i <= n && finw < 3; ++i)
			for (int j = i + 1; j <= n && finw < 3; ++j)
				if (w(i, j) + 1 > finw)
					for (int k = j + 1; k <= n && finw < 3; ++k)
						if (w(i, j) + w(j, k) + w(i, k) > finw)
							finw = w(i, j) + w(j, k) + w(i, k), pi = i, pj = j, pk = k;
		if (finw < 0)
			return false;
		std::vector<int> expandset;
		expandset.push_back(pi), expandset.push_back(pj), expandset.push_back(pk), sol.push_back(expandset),
		invertstate(pi, pj), invertstate(pj, pk), invertstate(pi, pk), expandset.clear();
		return ans += finw, true;
	}
	inline void solve()
	{
		while (expand()); report(ans);
		for (std::vector<int> expandset : sol)
			invert(expandset);
	}
}
void starmap(int nn, int mm, int kk, int pp, std::vector<int> edgfir, std::vector<int> edgsec)
{
	sol.clear(), opc = 0,
	n = nn, ans = m = mm, k = kk, plim = pp;
	for (int i = 1; i <= n; ++i)
		g[i].reset();
	for (int i = 0; i < m; ++i)
		g[std::min(edgfir[i], edgsec[i])].set(std::max(edgfir[i], edgsec[i]));
	if (n <= 18)
		return task2::solve();
	else if (k == 3)
		return task3::solve();
}