#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {}
int n, m, k, p;
const int N = 510;
vector<int> adj[N];
int mp[N][N], res, id[N][N];
using uchar = unsigned char;
uchar vis[1 << 28];
namespace Solve_3
{
	vector<tuple<int, int, int>> path, rpath;
	int fnal, pp[110][110][110];
	inline void dfs(int mask, int now, int dep)
	{
		if (now <= res - 3 || vis[mask])
			return;
		if (fnal)
			return;
		vis[mask] = 1;
		if (res < now)
		{
			res = now;
			rpath = path;
			if (res == n * (n - 1) / 2)
			{
				report(res);
				fnal = 1;
				for (auto &X : rpath)
					invert({get<0>(X), get<1>(X), get<2>(X)});
				return;
			}
		}
		if (dep > p)
			return;
		for (int i = 1; i < n - 1; ++i)
			for (int j = i + 1; j < n; ++j)
				for (int k = j + 1; k <= n; ++k)
					if (!pp[i][j][k])
				{
					pp[i][j][k] = 1;
					int nr = now, nm = mask;
					now -= mp[i][j] + mp[i][k] + mp[j][k];
					if (mp[i][j])
						mask ^= (1 << id[i][j]);
					else
						mask |= (1 << id[i][j]);
					if (mp[j][k])
						mask ^= (1 << id[j][k]);
					else
						mask |= (1 << id[j][k]);
					if (mp[i][k])
						mask ^= (1 << id[i][k]);
					else
						mask |= (1 << id[i][k]);
					mp[i][j] ^= 1, mp[i][k] ^= 1, mp[j][k] ^= 1;
					path.emplace_back(i, j, k);
					now += mp[i][j] + mp[i][k] + mp[j][k];
					dfs(mask, now, dep + 1);
					path.pop_back();
					if (fnal)
						return;
					mp[i][j] ^= 1, mp[i][k] ^= 1, mp[j][k] ^= 1;
					now = nr, mask = nm;
					pp[i][j][k] = 0;
				}
	}
}
namespace Solve_4
{
	vector<tuple<int, int, int, int>> path, rpath;
	int fnal, pp[10][10][10][10];
	inline void dfs(int mask, int now, int dep)
	{
		if (now <= res - 4 || vis[mask])
			return;
		if (fnal)
			return;
		vis[mask] = 1;
		if (res < now)
		{
			res = now;
			rpath = path;
			if (res == n * (n - 1) / 2)
			{
				report(res);
				fnal = 1;
				for (auto &X : rpath)
					invert({get<0>(X), get<1>(X), get<2>(X), get<3>(X)});
				return;
			}
		}
		if (dep > p)
			return;
		for (int i = 1; i < n - 2; ++i)
			for (int j = i + 1; j < n - 1; ++j)
				for (int k = j + 1; k < n; ++k)
					for (int h = k + 1; h <= n; ++h)
					if (!pp[i][j][k][h])
				{
					pp[i][j][k][h] = 1;
					int nr = now, nm = mask;
					now -= mp[i][j] + mp[i][k] + mp[j][k] + mp[i][h] + mp[j][h] + mp[k][h];
					if (mp[i][j])
						mask ^= (1 << id[i][j]);
					else
						mask |= (1 << id[i][j]);
					if (mp[j][k])
						mask ^= (1 << id[j][k]);
					else
						mask |= (1 << id[j][k]);
					if (mp[i][k])
						mask ^= (1 << id[i][k]);
					else
						mask |= (1 << id[i][k]);
					if (mp[i][h])
						mask ^= (1 << id[i][h]);
					else
						mask |= (1 << id[i][h]);
					if (mp[j][h])
						mask ^= (1 << id[j][h]);
					else
						mask |= (1 << id[j][h]);
					if (mp[k][h])
						mask ^= (1 << id[k][h]);
					else
						mask |= (1 << id[k][h]);
					mp[i][j] ^= 1, mp[i][k] ^= 1, mp[j][k] ^= 1;
					mp[i][h] ^= 1, mp[j][h] ^= 1, mp[k][h] ^= 1;
					path.emplace_back(i, j, k, h);
					now += mp[i][j] + mp[i][k] + mp[j][k] + mp[i][h] + mp[j][h] + mp[k][h];
					dfs(mask, now, dep + 1);
					path.pop_back();
					if (fnal)
						return;
					mp[i][j] ^= 1, mp[i][k] ^= 1, mp[j][k] ^= 1;
					mp[i][h] ^= 1, mp[j][h] ^= 1, mp[k][h] ^= 1;
					now = nr, mask = nm;
					pp[i][j][k][h] = 0;
				}
	}
}
namespace Solve_5
{
	vector<tuple<int, int, int, int, int>> path, rpath;
	int fnal, pp[10][10][10][10][10];
	inline void dfs(int mask, int now, int dep)
	{
		if (now <= res - 5 || vis[mask])
			return;
		if (fnal)
			return;
		vis[mask] = 1;
		if (res < now)
		{
			res = now;
			rpath = path;
			if (res == n * (n - 1) / 2)
			{
				report(res);
				fnal = 1;
				for (auto &X : rpath)
					invert({get<0>(X), get<1>(X), get<2>(X), get<3>(X), get<4>(X)});
				return;
			}
		}
		if (dep > p)
			return;
		for (int i = 1; i < n - 3; ++i)
			for (int j = i + 1; j < n - 2; ++j)
				for (int k = j + 1; k < n - 1; ++k)
					for (int h = k + 1; h < n; ++h)
						for (int u = h + 1; u <= n; ++u)
					if (!pp[i][j][k][h][u])
				{
					pp[i][j][k][h][u] = 1;
					int nr = now, nm = mask;
					now -= mp[i][j] + mp[i][k] + mp[j][k] + mp[i][h] + mp[j][h] + mp[k][h] + mp[i][u] + mp[j][u] + mp[k][u] + mp[h][u];
					if (mp[i][j])
						mask ^= (1 << id[i][j]);
					else
						mask |= (1 << id[i][j]);
					if (mp[j][k])
						mask ^= (1 << id[j][k]);
					else
						mask |= (1 << id[j][k]);
					if (mp[i][k])
						mask ^= (1 << id[i][k]);
					else
						mask |= (1 << id[i][k]);
					if (mp[i][h])
						mask ^= (1 << id[i][h]);
					else
						mask |= (1 << id[i][h]);
					if (mp[j][h])
						mask ^= (1 << id[j][h]);
					else
						mask |= (1 << id[j][h]);
					if (mp[k][h])
						mask ^= (1 << id[k][h]);
					else
						mask |= (1 << id[k][h]);
					if (mp[i][u])
						mask ^= (1 << id[i][u]);
					else
						mask |= (1 << id[i][u]);
					if (mp[j][u])
						mask ^= (1 << id[j][u]);
					else
						mask |= (1 << id[j][u]);
					if (mp[k][u])
						mask ^= (1 << id[k][u]);
					else
						mask |= (1 << id[k][u]);
					if (mp[h][u])
						mask ^= (1 << id[h][u]);
					else
						mask |= (1 << id[h][u]);
					mp[i][j] ^= 1, mp[i][k] ^= 1, mp[j][k] ^= 1;
					mp[i][h] ^= 1, mp[j][h] ^= 1, mp[k][h] ^= 1;
					mp[i][u] ^= 1, mp[j][u] ^= 1, mp[k][u] ^= 1, mp[h][u] ^= 1;
					path.emplace_back(i, j, k, h, u);
					now += mp[i][j] + mp[i][k] + mp[j][k] + mp[i][h] + mp[j][h] + mp[k][h] + mp[i][u] + mp[j][u] + mp[k][u] + mp[h][u];
					dfs(mask, now, dep + 1);
					path.pop_back();
					if (fnal)
						return;
					mp[i][j] ^= 1, mp[i][k] ^= 1, mp[j][k] ^= 1;
					mp[i][h] ^= 1, mp[j][h] ^= 1, mp[k][h] ^= 1;
					mp[i][u] ^= 1, mp[j][u] ^= 1, mp[k][u] ^= 1, mp[h][u] ^= 1;
					now = nr, mask = nm;
					pp[i][j][k][h][u] = 0;
				}
	}
}
namespace Solve_6
{
	vector<tuple<int, int, int, int, int, int>> path, rpath;
	int fnal, pp[10][10][10][10][10][10];
	inline void dfs(int mask, int now, int dep)
	{
		if (now <= res - 8 || vis[mask])
			return;
		if (fnal)
			return;
		vis[mask] = 1;
		if (res < now)
		{
			res = now;
			rpath = path;
			if (res == n * (n - 1) / 2)
			{
				report(res);
				fnal = 1;
				for (auto &X : rpath)
					invert({get<0>(X), get<1>(X), get<2>(X), get<3>(X), get<4>(X), get<5>(X)});
				return;
			}
		}
		if (dep > p)
			return;
		for (int i = 1; i < n - 4; ++i)
			for (int j = i + 1; j < n - 3; ++j)
				for (int k = j + 1; k < n - 2; ++k)
					for (int h = k + 1; h < n - 1; ++h)
						for (int u = h + 1; u < n; ++u)
							for (int l = u + 1; l <= n; ++l)
					if (!pp[i][j][k][h][u][l])
				{
					pp[i][j][k][h][u][l] = 1;
					int nr = now, nm = mask;
					now -= mp[i][j] + mp[i][k] + mp[j][k] + mp[i][h] + mp[j][h] + mp[k][h] + mp[i][u] + mp[j][u] + mp[k][u] + mp[h][u] + mp[i][l] + mp[j][l] + mp[k][l] + mp[h][l] + mp[u][l];
					if (mp[i][j])
						mask ^= (1 << id[i][j]);
					else
						mask |= (1 << id[i][j]);
					if (mp[j][k])
						mask ^= (1 << id[j][k]);
					else
						mask |= (1 << id[j][k]);
					if (mp[i][k])
						mask ^= (1 << id[i][k]);
					else
						mask |= (1 << id[i][k]);
					if (mp[i][h])
						mask ^= (1 << id[i][h]);
					else
						mask |= (1 << id[i][h]);
					if (mp[j][h])
						mask ^= (1 << id[j][h]);
					else
						mask |= (1 << id[j][h]);
					if (mp[k][h])
						mask ^= (1 << id[k][h]);
					else
						mask |= (1 << id[k][h]);
					if (mp[i][u])
						mask ^= (1 << id[i][u]);
					else
						mask |= (1 << id[i][u]);
					if (mp[j][u])
						mask ^= (1 << id[j][u]);
					else
						mask |= (1 << id[j][u]);
					if (mp[k][u])
						mask ^= (1 << id[k][u]);
					else
						mask |= (1 << id[k][u]);
					if (mp[h][u])
						mask ^= (1 << id[h][u]);
					else
						mask |= (1 << id[h][u]);
					if (mp[i][l])
						mask ^= (1 << id[i][l]);
					else
						mask |= (1 << id[i][l]);
					if (mp[j][l])
						mask ^= (1 << id[j][l]);
					else
						mask |= (1 << id[j][l]);
					if (mp[k][l])
						mask ^= (1 << id[k][l]);
					else
						mask |= (1 << id[k][l]);
					if (mp[h][l])
						mask ^= (1 << id[h][l]);
					else
						mask |= (1 << id[h][l]);
					if (mp[u][l])
						mask ^= (1 << id[u][l]);
					else
						mask |= (1 << id[u][l]);
					mp[i][j] ^= 1, mp[i][k] ^= 1, mp[j][k] ^= 1;
					mp[i][h] ^= 1, mp[j][h] ^= 1, mp[k][h] ^= 1;
					mp[i][u] ^= 1, mp[j][u] ^= 1, mp[k][u] ^= 1, mp[h][u] ^= 1;
					mp[i][l] ^= 1, mp[j][l] ^= 1, mp[k][l] ^= 1, mp[h][l] ^= 1, mp[u][l] ^= 1;
					path.emplace_back(i, j, k, h, u, l);
					now += mp[i][j] + mp[i][k] + mp[j][k] + mp[i][h] + mp[j][h] + mp[k][h] + mp[i][u] + mp[j][u] + mp[k][u] + mp[h][u] + mp[i][l] + mp[j][l] + mp[k][l] + mp[h][l] + mp[u][l];
					dfs(mask, now, dep + 1);
					path.pop_back();
					if (fnal)
						return;
					mp[i][j] ^= 1, mp[i][k] ^= 1, mp[j][k] ^= 1;
					mp[i][h] ^= 1, mp[j][h] ^= 1, mp[k][h] ^= 1;
					mp[i][u] ^= 1, mp[j][u] ^= 1, mp[k][u] ^= 1, mp[h][u] ^= 1;
					mp[i][l] ^= 1, mp[j][l] ^= 1, mp[k][l] ^= 1, mp[h][l] ^= 1, mp[u][l] ^= 1;
					now = nr, mask = nm;
					pp[i][j][k][h][u][l] = 0;
				}
	}
}
void starmap(int nn, int mm, int kk, int pp, std::vector<int> uu, std::vector<int> vv)
{
	n = nn, m = mm, k = kk, p = pp;
	for (int i = 0; i <= n + 1; ++i)
		adj[i].clear();
	memset(mp, 0, sizeof mp);
	for (int i = 0; i < m; ++i)
	{
		int u = uu[i], v = vv[i];
		adj[u].emplace_back(v);
		adj[v].emplace_back(u);
		mp[u][v] = mp[v][u] = 1;
	}
	int idx = 0;
	for (int i = 1; i <= n; ++i)
		for (int j = i + 1; j <= n; ++j)
			id[i][j] = idx++;
	res = m;
	int mask = 0;
	for (int i = 0; i < m; ++i)
		mask |= (1 << id[uu[i]][vv[i]]);
	if (k == 2)
	{
		report(n * (n - 1) / 2);
		for (int i = 1; i <= n; ++i)
			for (int j = i + 1; j <= n; ++j)
				if (!mp[i][j])
					invert({i, j});
	}
	else if (k == 3)
	{
		Solve_3::fnal = 0;
		memset(Solve_3::pp, 0, sizeof pp);
		Solve_3::path.clear(), Solve_3::rpath.clear();
		memset(vis, 0, sizeof vis) ;
		Solve_3::dfs(mask, res, 1);
		if (Solve_3::fnal)
			return;
		report(res);
		for (auto &X : Solve_3::rpath)
			invert({get<0>(X), get<1>(X), get<2>(X)});
	}
	else if (k == 4)
	{
		Solve_4::fnal = 0;
		memset(Solve_4::pp, 0, sizeof pp);
		Solve_4::path.clear(), Solve_4::rpath.clear();
		memset(vis, 0, sizeof vis) ;
		Solve_4::dfs(mask, res, 1);
		if (Solve_4::fnal)
			return;
		report(res);
		for (auto &X : Solve_4::rpath)
			invert({get<0>(X), get<1>(X), get<2>(X), get<3>(X)});
	}
	else if (k == 5)
	{
		Solve_5::fnal = 0;
		memset(Solve_5::pp, 0, sizeof pp);
		Solve_5::path.clear(), Solve_5::rpath.clear();
		memset(vis, 0, sizeof vis) ;
		Solve_5::dfs(mask, res, 1);
		if (Solve_5::fnal)
			return;
		report(res);
		for (auto &X : Solve_5::rpath)
			invert({get<0>(X), get<1>(X), get<2>(X), get<3>(X), get<4>(X)});
	}
	else
	{
		Solve_6::fnal = 0;
		memset(Solve_6::pp, 0, sizeof pp);
		Solve_6::path.clear(), Solve_6::rpath.clear();
		memset(vis, 0, sizeof vis) ;
		Solve_6::dfs(mask, res, 1);
		if (Solve_6::fnal)
			return;
		report(res);
		for (auto &X : Solve_6::rpath)
			invert({get<0>(X), get<1>(X), get<2>(X), get<3>(X), get<4>(X), get<5>(X)});
	}
}

//  g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static -Wall -Wextra -lm -Wl,--stack=998244353
