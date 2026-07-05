#include <cstdio>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cassert>
typedef long long intt;

const int MX = 100010;

std::vector <int> T[MX];

namespace solvec
{
int rt;

void init(int n)
{
	for (int i = 1; i <= n; i++)
		if (T[i].size() == n - 1)
		{
			rt = i;
			break;
		}
}

inline int f(int x, int y)
{
	return x == y ? 1 : x == rt ? 2 : y == rt ? 2 : 3;
}

int query(int s, int t, int ox, int oy, int r)
{
	std::vector <int> x = ox ? s == t ? std::vector <int> { s } : s == rt or t == rt ? std::vector <int> { s, t } : std::vector <int> { s, t, rt } : std::vector <int> { s }, y = oy ? s == t ? std::vector <int> { t } : s == rt or t == rt ? std::vector <int> { s, t } : std::vector <int> { s, t, rt } : std::vector <int> { t };
	int ret = 0;
	for (int u : x)
		for (int v : y)
			ret += f(u, v) <= r;
	return ret;
}
}

namespace solve1
{
namespace HLD
{
int fa[MX], siz[MX], dep[MX], hs[MX], top[MX];

void DFS(int u)
{
	siz[u] = 1;
	for (int v : T[u])
		if (v != fa[u])
		{
			fa[v] = u;
			dep[v] = dep[u] + 1;
			DFS(v);
			siz[u] += siz[v];
			if (siz[v] > siz[hs[u]])
				hs[u] = v;
		}
}

void DFS1(int u, int tp)
{
	top[u] = tp;
	if (hs[u])
		DFS1(hs[u], tp);
	for (int v : T[u])
		if (v != fa[u] and v != hs[u])
			DFS1(v, v);
}

int lca(int u, int v)
{
	while (top[u] != top[v])
	{
		if (dep[top[u]] > dep[top[v]])
			std::swap(u, v);
		v = fa[top[v]];
	}
	return dep[u] < dep[v] ? u : v;
}

int dis(int u, int v)
{
	return dep[u] + dep[v] - (dep[lca(u, v)] << 1);
}
}

void init(int n)
{
	HLD::DFS(1);
	HLD::DFS1(1, 1);
}

int query(int s, int t, int ox, int oy, int r)
{
	return ox and oy ? HLD::dis(s, t) + 1 : ox or oy or s == t;
}
}

namespace solve2
{
int fa[MX], n;

inline int e(int u, int v)
{
	return fa[u] == v ? u : v + n;
}

inline int ue(int e)
{
	return e <= n ? e : fa[e - n];
}

inline int ve(int e)
{
	return e <= n ? fa[e] : e - n;
}

std::vector <int> E[MX];
bool cmp(int, int);

void sort(int e)
{
	static bool vis[MX];
	static int ex[MX];

	if (not vis[ve(e)])
	{
		vis[ve(e)] = true;
		ex[ve(e)] = ue(e);
		for (int v : T[ve(e)])
			if (v != ue(e))
				E[ve(e)].push_back(solve2::e(ve(e), v));
		std::sort(E[ve(e)].begin(), E[ve(e)].end(), cmp);
	}
	else if (ex[ve(e)] and ex[ve(e)] != ue(e))
	{
		E[ve(e)].push_back(solve2::e(ve(e), ex[ve(e)]));
		std::inplace_merge(E[ve(e)].begin(), E[ve(e)].end() - 1, E[ve(e)].end(), cmp);
		ex[ve(e)] = 0;
	}
}

bool cmp(int a, int b)
{
	struct hash
	{
		std::size_t operator() (const std::pair <int, int>& pr) const
		{
			return (intt)pr.first * n + pr.second % 998244353;
		}
	};
	static std::unordered_map <std::pair <int, int>, bool, hash> mp;

	if (not mp.count({ a, b }))
	{
		sort(a);
		auto ea = E[ve(a)];
		sort(b);
		auto eb = E[ve(b)];
		bool eq = true, &ret = mp[{ a, b }];
		int i = 0, j = 0;
		for (; (i += i < ea.size() and ve(ea[i]) == ue(a)) < ea.size() and (j += j < eb.size() and ve(eb[j]) == ue(b)) < eb.size(); i++, j++)
			if (cmp(ea[i], eb[j]))
			{
				ret = true;
				eq = false;
				break;
			}
			else if (cmp(eb[j], ea[i]))
			{
				eq = false;
				break;
			}
		if (eq)
		{
			int exa = 0, exb = 0;
			for (; i < ea.size(); exa += ve(ea[i++]) != ue(a));
			for (; j < eb.size(); exb += ve(eb[j++]) != ue(b));
			ret = exa > exb;
		}
	}
	return mp[{ a, b }];
}

void init(int n)
{
	static const auto DFS = [](const auto& self, int u) -> void
	{
		for (int v : T[u])
			if (v != fa[u])
				fa[v] = u,
				self(self, v);
	};

	solve2::n = n;
	DFS(DFS, 1);
}

int query(int s, int t, int ox, int oy, int r)
{
	if (s == t)
		return 1;

	if (fa[s] != t and fa[t] != s)
		return 0;
	std::vector <int> vec;
	for (int v : T[s])
		if (cmp(e(s, v), e(s, t)))
			return 0;
	return 1;
}
}

namespace solve
{
const int MX = 2010;

int fa[MX], n;

inline int e(int u, int v)
{
	return fa[u] == v ? u : v + n;
}

inline int ue(int e)
{
	return e <= n ? e : fa[e - n];
}

inline int ve(int e)
{
	return e <= n ? fa[e] : e - n;
}

std::vector <int> E[MX];
int ord[MX << 1], dis[MX][MX];
bool cmp(int, int);

void sort(std::vector <int>& vec)
{
	for (int i = vec.size(); i--; )
		for (int j = 1; j < vec.size(); j++)
			if (cmp(vec[j], vec[j - 1]))
				std::swap(vec[j], vec[j - 1]);
}

void sort(int e)
{
	static bool vis[MX];
	static int ex[MX];

	if (not vis[ve(e)])
	{
		vis[ve(e)] = true;
		ex[ve(e)] = ue(e);
		for (int v : T[ve(e)])
			if (v != ue(e))
				E[ve(e)].push_back(solve::e(ve(e), v));
		std::sort(E[ve(e)].begin(), E[ve(e)].end(), cmp);
	}
	else if (ex[ve(e)] and ex[ve(e)] != ue(e))
	{
		E[ve(e)].push_back(solve::e(ve(e), ex[ve(e)]));
		std::inplace_merge(E[ve(e)].begin(), E[ve(e)].end() - 1, E[ve(e)].end(), cmp);
		ex[ve(e)] = 0;
	}
}

bool cmp(int a, int b)
{
	static bool res[MX << 1][MX << 1], vis[MX << 1][MX << 1];

	if (not vis[a][b])
	{
		vis[a][b] = true;
		sort(a);
		auto ea = E[ve(a)];
		sort(b);
		auto eb = E[ve(b)];
		bool eq = true;
		int i = 0, j = 0;
		for (; (i += i < ea.size() and ve(ea[i]) == ue(a)) < ea.size() and (j += j < eb.size() and ve(eb[j]) == ue(b)) < eb.size(); i++, j++)
			if (cmp(ea[i], eb[j]))
			{
				res[a][b] = true;
				eq = false;
				break;
			}
			else if (cmp(eb[j], ea[i]))
			{
				eq = false;
				break;
			}
		if (eq)
		{
			int exa = 0, exb = 0;
			for (; i < ea.size(); exa += ve(ea[i++]) != ue(a));
			for (; j < eb.size(); exb += ve(eb[j++]) != ue(b));
			res[a][b] = exa > exb;
		}
	}
	return res[a][b];
}

void init(int n)
{
	static const auto DFS = [](const auto& self, int u) -> void
	{
		for (int v : T[u])
			if (v != fa[u])
				fa[v] = u,
				self(self, v);
	};

	solve::n = n;
	DFS(DFS, 1);
	for (int i = 1; i <= n; i++)
	{
		static const auto DFS = [](const auto& self, int u, int dis[], int fr = 0) -> void
		{
			for (int v : T[u])
				if (v != fr)
					dis[v] = dis[u] + 1,
					self(self, v, dis, u);
		};

		DFS(DFS, i, dis[i]);
	}
	int p = 0;
	for (int i = 2; i <= n; i++)
		ord[++p] = i;
	for (int i = n + 2; i <= n << 1; i++)
		ord[++p] = i;
	std::sort(ord + 1, ord + (n << 1) - 1, cmp);
}

int query(int s, int t, int ox, int oy, int r)
{
	if (s == t)
		return r == 1;

	int u = 0;
	for (int v : T[t])
		if (dis[s][v] < dis[s][t])
		{
			u = v;
			break;
		}
	int f = 2;
	for (int i = 1; cmp(ord[i], e(u, t)) and f <= r; i++)
		f += dis[s][ue(ord[i])] < dis[s][ve(ord[i])];
	return f <= r;
}
}

namespace solve1e5
{
namespace HLD
{
int fa[MX], siz[MX], dep[MX], hs[MX], top[MX];

void DFS(int u)
{
	siz[u] = 1;
	for (int v : T[u])
		if (v != fa[u])
		{
			fa[v] = u;
			dep[v] = dep[u] + 1;
			DFS(v);
			siz[u] += siz[v];
			if (siz[v] > siz[hs[u]])
				hs[u] = v;
		}
}

void DFS1(int u, int tp)
{
	top[u] = tp;
	if (hs[u])
		DFS1(hs[u], tp);
	for (int v : T[u])
		if (v != fa[u] and v != hs[u])
			DFS1(v, v);
}

int lca(int u, int v)
{
	while (top[u] != top[v])
	{
		if (dep[top[u]] > dep[top[v]])
			std::swap(u, v);
		v = fa[top[v]];
	}
	return dep[u] < dep[v] ? u : v;
}

int dis(int u, int v)
{
	return dep[u] + dep[v] - (dep[lca(u, v)] << 1);
}
}

int fa[MX], n;

inline int e(int u, int v)
{
	return fa[u] == v ? u : v + n;
}

inline int ue(int e)
{
	return e <= n ? e : fa[e - n];
}

inline int ve(int e)
{
	return e <= n ? fa[e] : e - n;
}

std::vector <int> E[MX];
int ord[MX];
bool cmp(int, int);

void sort(int e)
{
	static bool vis[MX];
	static int ex[MX];

	if (not vis[ve(e)])
	{
		vis[ve(e)] = true;
		ex[ve(e)] = ue(e);
		for (int v : T[ve(e)])
			if (v != ue(e))
				E[ve(e)].push_back(solve1e5::e(ve(e), v));
		std::sort(E[ve(e)].begin(), E[ve(e)].end(), cmp);
	}
	else if (ex[ve(e)] and ex[ve(e)] != ue(e))
	{
		E[ve(e)].push_back(solve1e5::e(ve(e), ex[ve(e)]));
		std::inplace_merge(E[ve(e)].begin(), E[ve(e)].end() - 1, E[ve(e)].end(), cmp);
		ex[ve(e)] = 0;
	}
}

bool cmp(int a, int b)
{
	struct hash
	{
		std::size_t operator() (const std::pair <int, int>& pr) const
		{
			return (intt)pr.first * n + pr.second % 998244353;
		}
	};
	static std::unordered_map <std::pair <int, int>, bool, hash> mp;

	if (not mp.count({ a, b }))
	{
		sort(a);
		auto ea = E[ve(a)];
		sort(b);
		auto eb = E[ve(b)];
		bool eq = true, &ret = mp[{ a, b }];
		int i = 0, j = 0;
		for (; (i += i < ea.size() and ve(ea[i]) == ue(a)) < ea.size() and (j += j < eb.size() and ve(eb[j]) == ue(b)) < eb.size(); i++, j++)
			if (cmp(ea[i], eb[j]))
			{
				ret = true;
				eq = false;
				break;
			}
			else if (cmp(eb[j], ea[i]))
			{
				eq = false;
				break;
			}
		if (eq)
		{
			int exa = 0, exb = 0;
			for (; i < ea.size(); exa += ve(ea[i++]) != ue(a));
			for (; j < eb.size(); exb += ve(eb[j++]) != ue(b));
			ret = exa > exb;
		}
	}
	return mp[{ a, b }];
}

int pos[MX];

void init(int n)
{
	static const auto DFS = [](const auto& self, int u) -> void
	{
		for (int v : T[u])
			if (v != fa[u])
				fa[v] = u,
				self(self, v);
	};

	solve1e5::n = n;
	DFS(DFS, 1);
	HLD::DFS(1);
	HLD::DFS1(1, 1);
	int p = 0;
	for (int i = 2; i <= n; i++)
		ord[++p] = n + i;
	std::sort(ord + 1, ord + n, cmp);
	pos[ord[1] - n] = 1;
	for (int i = 2, lst = 1; i < n; i++)
		pos[ord[i] - n] = cmp(ord[i - 1], ord[i]) ? lst = i : lst;
}

int query(int s, int t, int ox, int oy, int r)
{
	if (s == t)
		return r == 1;

	int tu = 0;
	for (int v : T[t])
		if (HLD::dis(s, v) < HLD::dis(s, t))
		{
			tu = v;
			break;
		}
	int f = 1 + pos[t];
	for (int u = s; fa[u]; u = fa[u])
		f += cmp(e(u, fa[u]), e(tu, t)) - cmp(e(fa[u], u), e(tu, t));
	return f <= r;
}
}

int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c, n;
	scanf("%d%d", &c, &n);
	for (int i = 1, u, v; i < n; i++)
		scanf("%d%d", &u, &v),
		T[u].push_back(v),
		T[v].push_back(u);
	if (c == 1)
		solvec::init(n);
	else if (c == 2)
		solve1::init(n);
	else if (c <= 4)
		solve2::init(n);
	else if (c <= 8)
		solve::init(n);
	else
		solve1e5::init(n);
	int m, s, t, ox, oy, r;
	scanf("%d", &m);
	while (m--)
	{
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		printf("%d\n", c == 1 ? solvec::query(s, t, ox, oy, r) : c == 2 ? solve1::query(s, t, ox, oy, r) : c <= 4 ? solve2::query(s, t, ox, oy, r) : c <= 8 ? solve::query(s, t, ox, oy, r) : solve1e5::query(s, t, ox, oy, r));
	}
}