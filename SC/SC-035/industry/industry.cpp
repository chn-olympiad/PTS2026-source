#include <cstdio>
#include <vector>
#define lowbit(x) ((x) & (-(x)))
namespace FastIn
{
	const int S = 4e6 + 7;
	char *p1, *p2, buf[S];
	#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, S, stdin), p1 == p2) ? EOF : *p1++)
	inline void read(int &x)
	{
		x = 0;
		char c = gc();
		while (c < '0' || c > '9')
			c = gc();
		for (; c >= '0' && c <= '9'; c = gc())
			x = (x << 3) + (x << 1) + (c & 15);
	}
	#undef gc
}
using FastIn::read;
const int MAXN = 1e5 + 7;
struct Edge { int v, nxt; } e[MAXN << 1];
int sid, n, m, tim, idx = 1, h[MAXN];
struct HLDNode { int fa, dep, siz, tp, dfn, hs; } tr[MAXN];
inline void add(const int &u, const int &v) { e[++idx] = {v, h[u]}, h[u] = idx; }
namespace task1
{
	std::vector<int> d, sx, sy;
	int flowercenter;
	inline bool chkspecial()
	{
		d.resize(n + 7);
		for (int u = 1; u <= n; ++u)
			for (int i = h[u]; i; i = e[i].nxt)
				++d[u];
		for (int i = 1; i <= n; ++i)
			if (d[i] > 1)
				if (flowercenter)
					return false;
				else
					flowercenter = i;
		return true;
	}
	inline bool solve(const int &x, const int &y, const int &rk)
	{
		return x == flowercenter ?
			(y == flowercenter ? rk >= 1 : rk >= 2) :
			(x == y ? rk >= 1 : (y == flowercenter ? rk >= 2 : rk >= 3));
	}
	inline void solve()
	{
		read(m);
		for (int te = 1, s, t, ox, oy, rk; te <= m; ++te)
		{
			read(s), read(t), read(ox), read(oy), read(rk);
			sx.clear(), sy.clear();
			if (ox)
				if (s == t)
					sx.push_back(s);
				else if (s == flowercenter || t == flowercenter)
					sx.push_back(s), sx.push_back(t);
				else
					sx.push_back(s), sx.push_back(t), sx.push_back(flowercenter);
			else
				sx.push_back(s);
			if (oy)
				if (s == t)
					sy.push_back(s);
				else if (s == flowercenter || t == flowercenter)
					sy.push_back(s), sy.push_back(t);
				else
					sy.push_back(s), sy.push_back(t), sy.push_back(flowercenter);
			else
				sy.push_back(t);
			int ans = 0;
			for (const int &i : sx)
				for (const int &j : sy)
					solve(i, j, rk) && ++ans;
			printf("%d\n", ans);
		}
	}
}
namespace SgT
{
	struct SgTNode
	{
		int sum, tag;
		inline void apltag(const int &tg, const int &len) { sum += tg * len, tag += tg; }
	} tr[MAXN << 2];
	#define ls rt << 1
	#define rs (rt << 1) | 1
	#define lson l, mid, rt << 1
	#define rson mid + 1, r, (rt << 1) | 1
	inline void pushdown(const int &rt, const int &llen, const int &rlen) { tr[rt].tag && (tr[ls].apltag(tr[rt].tag, llen), tr[rs].apltag(tr[rt].tag, rlen), tr[rt].tag = 0); }
	void update(const int &L, const int &R, const int &val, const int &l, const int &r, const int &rt)
	{
		if (L <= l && r <= R)
			return tr[rt].apltag(val, r - l + 1);
		int mid = (l + r) >> 1;
		pushdown(rt, mid - l + 1, r - mid);
		if (L <= mid)
			update(L, R, val, lson);
		if (R > mid)
			update(L, R, val, rson);
		tr[rt].sum = tr[ls].sum + tr[rs].sum;
	}
	int query(const int &L, const int &R, const int &l, const int &r, const int &rt)
	{
		if (L <= l && r <= R)
			return tr[rt].sum;
		int mid = (l + r) >> 1, res = 0;
		pushdown(rt, mid - l + 1, r - mid);
		if (L <= mid)
			res += query(L, R, lson);
		if (R > mid)
			res += query(L, R, rson);
		return res;
	}
}
void DFS1(const int &u)
{
	tr[u].dep = tr[tr[u].fa].dep + 1, tr[u].siz = 1;
	for (int i = h[u], v = e[i].v; i; v = e[i = e[i].nxt].v)
		v != tr[u].fa && (tr[v].fa = u, DFS1(v), tr[u].siz += tr[v].siz, tr[v].siz > tr[tr[u].hs].siz && (tr[u].hs = v));
}
void DFS2(const int &u, const int &t)
{
	tr[u].dfn = ++tim, tr[u].tp = t;
	if (tr[u].hs)
		DFS2(tr[u].hs, t);
	for (int i = h[u], v = e[i].v; i; v = e[i = e[i].nxt].v)
		v != tr[u].fa && v != tr[u].hs && (DFS2(v, v), true);
}
inline void update(int u, int v, const int &val)
{
	for (; tr[u].tp != tr[v].tp; u = tr[tr[u].tp].fa)
		tr[tr[u].tp].dep < tr[tr[v].tp].dep && (std::swap(u, v), true), SgT::update(tr[tr[u].tp].dfn, tr[u].dfn, val, 1, n, 1);
	tr[u].dep > tr[v].dep && (std::swap(u, v), true), SgT::update(tr[u].dfn, tr[v].dfn, val, 1, n, 1);
}
inline int query(int u, int v)
{
	int res = 0;
	for (; tr[u].tp != tr[v].tp; u = tr[tr[u].tp].fa)
		tr[tr[u].tp].dep < tr[tr[v].tp].dep && (std::swap(u, v), true), res += SgT::query(tr[tr[u].tp].dfn, tr[u].dfn, 1, n, 1);
	return tr[u].dep > tr[v].dep  && (std::swap(u, v), true), res += SgT::query(tr[u].dfn, tr[v].dfn, 1, n, 1);
}
int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	read(sid), read(n);
	for (int i = 1, u, v; i < n; ++i)
		read(u), read(v), add(u, v), add(v, u);
	if (task1::chkspecial())
		return task1::solve(), 0;
	DFS1(1), DFS2(1, 1), read(m);
	for (int te = 1, s, t, ox, oy, rk; te <= m; ++te)
		read(s), read(t), read(ox), read(oy), read(rk),
		ox ? update(s, t, 1) : update(s, s, 1),
		printf("%d\n", oy ? query(s, t) : query(t, t)),
		ox ? update(s, t, -1) : update(s, s, -1);
	fclose(stdin), fclose(stdout);
	return 0;
}