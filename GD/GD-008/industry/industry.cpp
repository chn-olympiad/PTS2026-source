#include <bits/stdc++.h>
typedef long long LL;

char buf[1 << 20], *p1 = 0, *p2 = 0;
#define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), (p1 == p2)) ? 0 : (*p1++))
int read()
{
	int s = 0; int f = 1, c = getchar();
	for (; !isdigit(c); c = getchar()) f ^= (c == '-');
	for (; isdigit(c); c = getchar()) s = s * 10 + (c ^ 48);
	return f ? s : -s;
}
template<typename T> 
void write(T x, char end = '\n')
{
	if (x < 0) putchar('-'), x = -x; 
	static int d[100]; int cur = 0;
	do { d[++cur] = x % 10; } while (x /= 10);
	while (cur) putchar('0' ^ d[cur--]);
	putchar(end);
}
const int inf = 0x3f3f3f3f;
const LL INF = 0x3f3f3f3f3f3f3f3fll;
template<typename T>
void Fmax(T& x, T y){ if (x < y) x = y; }
template<typename T>
void Fmin(T& x, T y){ if (y < x) x = y; }
const int MAXN = 100005, MAXV = 200005;
int Tid;
const int M1 = 998244353, M2 = 1e9 + 7;
struct Hash
{
	int v1, v2;
	Hash(){}
	Hash(int _v1, int _v2) : v1(_v1), v2(_v2){}
	friend Hash operator+(Hash x, Hash y){ return Hash((x.v1 + y.v1) % M1, (x.v2 + y.v2) % M2); }
	friend Hash operator-(Hash x, Hash y){ return Hash((x.v1 + M1 - y.v1) % M1, (x.v2 + M2 - y.v2) % M2); }
	friend Hash operator*(Hash x, Hash y){ return Hash((LL)x.v1 * y.v1 % M1, (LL)x.v2 * y.v2% M2); } 
	friend bool operator==(Hash x, Hash y){ return x.v1 == y.v1 && x.v2 == y.v2; }
} pw[MAXV];
const Hash Base(100009, 100000007);
namespace PT1
{
	const int MAXS = 10000005;
	int ls[MAXS], rs[MAXS], cnt[MAXS], tot = 0; Hash sgt[MAXS];
	void maintain(int x){ sgt[x] = sgt[ls[x]] + sgt[rs[x]]; cnt[x] = cnt[ls[x]] + cnt[rs[x]]; }
	void modify(int &x, int lst, int l, int r, int pos, int v)
	{
		assert(pos);
		x = ++tot;
		if (l == r)
		{
			cnt[x] = cnt[lst] + v;
			sgt[x] = pw[l] * Hash(cnt[x], cnt[x]);
			return ;
		}
		int mid = (l + r) >> 1;
		if (pos <= mid) modify(ls[x], ls[lst], l, mid, pos, v), rs[x] = rs[lst];
		else modify(rs[x], rs[lst], mid + 1, r, pos, v), ls[x] = ls[lst];
		maintain(x); 
	}
	bool cmp(int rtx, int rty, int l, int r)//true--->rtx < rty
	{
		if (sgt[rtx] == sgt[rty]) return false;
		if (l == r) return cnt[rtx] < cnt[rty];
		int mid = (l + r) >> 1;
		return sgt[rs[rtx]] == sgt[rs[rty]] ? cmp(ls[rtx], ls[rty], l, mid) : cmp(rs[rtx], rs[rty], mid + 1, r);
	} 
	void show(int x, int l, int r)
	{
		if (!x) return ;
		if (l == r) return printf("%dx%d\n", l, cnt[x]), void();
		int mid = (l + r) >> 1;
		show(ls[x], l, mid);
		show(rs[x], mid + 1, r);
	}
}
int n, Q, fa[MAXN], ht[MAXN], htson[MAXN], lim, ght[MAXN], V, a[MAXN], ag[MAXN];
int siz[MAXN], dfn[MAXN], dcnt, dep[MAXN], lb[MAXN];
std::vector<int> e[MAXN];
void setup(int x, int fat)
{
	ht[x] = 1, htson[x] = 0, fa[x] = fat;
	dep[x] = dep[fat] + 1;
	int p = lb[fat], q = lb[p];
	lb[x] = (dep[fat] - dep[p] == dep[p] - dep[q] ? q : fat);
	dfn[x] = ++dcnt, siz[x] = 1;
	for (int y : e[x]) if (y != fat)	
		setup(y, x), Fmax(ht[x], ht[y] + 1), siz[x] += siz[y];
	for (int y : e[x]) if (y != fat && ht[x] == ht[y] + 1)
	{
		if (!htson[x]) htson[x] = y;
		else htson[x] = -1;
	}
	if (htson[x] > 0)
	{
		ght[htson[x]] = 1;
		for (int y : e[x]) if (y != fa[x] && y != htson[x])
			Fmax(ght[htson[x]], ht[y] + 1);
	}
}
void dfs2(int x)
{
	int pre = 1;
	for (int y : e[x]) 
		if (y != fa[x]) Fmax(ght[y], pre), Fmax(pre, ht[y] + 1);
		else Fmax(pre, ght[x] + 1);
	pre = 1;
	for (int i = (int)e[x].size() - 1; i >= 0; i--)
	{
		int y = e[x][i];
		if (y != fa[x]) Fmax(ght[y], pre), Fmax(pre, ht[y] + 1);
		else Fmax(pre, ght[x] + 1);
	}
	for (int y : e[x]) if (y != fa[x]) dfs2(y);
}
void sort_subtree()
{
	static int rt[MAXN], rtg[MAXN];
	auto root = [](int x){ return x > 0 ? rt[x] : rtg[-x]; };
	auto equalt = [&](int x, int y){ return PT1::sgt[root(x)] == PT1::sgt[root(y)]; };
	auto lesst = [&](int x, int y){ return PT1::cmp(root(x), root(y), 1, lim); };
	auto show = [&](int x)
	{
		printf("-----------(%d)-----------\n", x);
		PT1::show(root(x), 1, lim);
		printf("--------------------------\n");
	};
	memset(rt + 1, 0, n << 2);
	memset(rtg + 1, 0, n << 2);
	lim = n * 2;
	pw[0] = Hash(1, 1);
	for (int i = 1; i <= n; i++)
		pw[i] = pw[i - 1] * Base;
	static std::vector<int> htid[MAXN];
	for (int i = 1; i <= n; i++)
	{
		htid[ht[i]].push_back(i);
		if (fa[i]) htid[ght[i]].push_back(-i);
	}
	V = 0;
	for (int i = 1; i <= n; i++)
	{
		std::sort(htid[i].begin(), htid[i].end(), std::greater<int>());
		for (int x : htid[i])
			if (x > 0)
			{
				for (int y : e[x]) if (y != fa[x])
					PT1::modify(rt[x], rt[x], 1, lim, a[y], 1), assert(a[y]);
			}
			else 
			{
				int y = -x;
				if (y == htson[fa[y]])
				{
					for (int z : e[fa[y]]) if (z != y)
					{
						if (z == fa[fa[y]]) PT1::modify(rtg[y], rtg[y], 1, lim, ag[fa[y]], 1);
						else PT1::modify(rtg[y], rtg[y], 1, lim, a[z], 1);
					}
				}
				else
				{
					PT1::modify(rtg[y], rt[fa[y]], 1, lim, a[y], -1);
					if (fa[y] != 1) PT1::modify(rtg[y], rtg[y], 1, lim, ag[fa[y]], 1);
				}
			}
		int lst = -1;
		std::sort(htid[i].begin(), htid[i].end(), lesst);
		for (int x : htid[i])
		{
//			printf("ht[%d]=%d\n", x, i);
			if (lst == -1 || !equalt(lst, x)) ++V;
			if (x > 0) a[x] = V;
			else ag[-x] = V;
			lst = x;
		}
	}
//	printf("??%d\n", lesst(-3, 3));
//	show(-3), show(3);
////	printf("!!%d\n", V);
//	for (int i = 1; i <= n; i++)
//		printf("%d(%d,%d): %d %d\n", i, ht[i], ght[i], a[i], ag[i]);
}
namespace PT2
{
	const int MAXS = 10000005;
	int sgt[MAXS], ls[MAXS], rs[MAXS], tot;
	void maintain(int x){ sgt[x] = sgt[ls[x]] + sgt[rs[x]];}
	void modify(int &x, int lst, int l, int r, int pos, int v)
	{
		x = ++tot;
		if (l == r) return sgt[x] = sgt[lst] + v, void();
		int mid = (l + r) >> 1;
		if (pos <= mid) modify(ls[x], ls[lst], l, mid, pos, v), rs[x] = rs[lst];
		else modify(rs[x], rs[lst], mid + 1, r, pos, v), ls[x] = ls[lst];
		maintain(x); 
//		printf("%d[%d,%d]=%d\n", x, l, r, sgt[x]);
	}
	int query(int x, int l, int r, int ql)
	{
		if (ql > r || !x) return 0;
		if (ql <= l) return sgt[x];
		int mid = (l + r) >> 1;
		if (ql <= mid) return query(ls[x], l, mid, ql) + sgt[rs[x]];
		return query(rs[x], mid + 1, r, ql);
	}
	void show(int x, int l, int r)
	{
		if (!x) return ;
		if (l == r) return printf("%dx%d\n", l, sgt[x]), void();
		int mid = (l + r) >> 1;
		show(ls[x], l, mid);
		show(rs[x], mid + 1, r);
	}
	int find(int x, int l, int r, int K)
	{
		if (!x || sgt[x] <= K) return l - 1;
		if (l == r) return l;
		int mid = (l + r) >> 1;
		if (sgt[rs[x]] <= K) return find(ls[x], l, mid, K - sgt[rs[x]]);
		return find(rs[x], mid + 1, r, K);
	}
}
bool contain(int x, int y){ return dfn[x] <= dfn[y] && dfn[y] < dfn[x] + siz[x]; }
int find_lst(int x, int y)
{
	while (dep[x] > dep[y] + 1)
		if (dep[lb[x]] > dep[y]) x = lb[x];
		else x = fa[x];
	return x;
}
int rtr[MAXN];
int rank(int x, int y)
{
	if (x == y) return 1;
	int val = !contain(y, x) ? a[y] : ag[find_lst(x, y)];
	return PT2::query(rtr[x], 1, V, val + 1) + 2;
}
void dfs3(int x)
{
	for (int y : e[x]) if (y != fa[x])
	{
		PT2::modify(rtr[y], rtr[x], 1, V, a[y], -1);
		PT2::modify(rtr[y], rtr[y], 1, V, ag[y], 1);
		dfs3(y);
	}
}
void init_rank()
{
	for (int i = 2; i <= n; i++)
		PT2::modify(rtr[1], rtr[1], 1, V, a[i], 1);
	dfs3(1);
}
void init()
{
	n = read();
	for (int i = 1; i < n; i++)
	{
		int u = read(), v = read();
		e[u].push_back(v), e[v].push_back(u);
	}
	setup(1, 0);
	for (int i = 2; i <= n; i++) ght[i] = 1;
	dfs2(1);
	sort_subtree();
	init_rank();
//	for (int i = 1; i <= n; i++)
//		for (int j = 1; j <= n; j++)
//			printf("%d%c", rank(i, j), " \n"[j == n]);
//	PT2::show(rtr[5], 1, V);
//	printf("??%d\n", rank(5, 4));
//	printf("??%d %d\n", contain(4, 5), PT2::query(rtr[5], 1, V, a[4] + 1));
}
std::vector<int> gen(int x, int y)
{
	std::vector<int> id, idy;
	if (dep[x] < dep[y]) std::swap(x, y);
	while (dep[x] > dep[y]) id.push_back(x), x = fa[x];
	while (x != y) id.push_back(x), idy.push_back(y), x = fa[x], y = fa[y];
	id.push_back(x);
	while (!idy.empty()) id.push_back(idy.back()), idy.pop_back();
	return id;
}
int LCA(int x, int y)
{
	if (dep[x] < dep[y]) std::swap(x, y);
	while (dep[x] > dep[y]) 
		if (dep[lb[x]] > dep[y]) x = lb[x];
		else x = fa[x];
	while (x != y) 
		if (lb[x] != lb[y]) x = lb[x], y = lb[y];
		else x = fa[x], y = fa[y];
	return x;
}
int Dist(int x, int y){ return dep[x] + dep[y] - 2 * dep[LCA(x, y)] + 1; }
int query(int s, int t, int x, int K, int opt)
{
	auto chk = [&](int y){ return y && (!opt ? rank(x, y) : rank(y, x)) <= K; };
	int lca = LCA(s, t);
	int res = 0;
	if (chk(lca))
	{
		res = dep[t] + dep[s] - 2 * dep[lca] + 1;
		while (dep[t] > dep[lca] && !chk(t))
			if (dep[lb[t]] > dep[lca] && !chk(lb[t])) res -= dep[t] - dep[lb[t]], t = lb[t];
			else res--, t = fa[t];
	}
	else
	{
		while (dep[s] > dep[lca] && chk(s))
			if (dep[lb[s]] > dep[lca] && chk(lb[s])) res += dep[s] - dep[lb[s]], s = lb[s];
			else res++, s = fa[s];
	}
	return res;
}
int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	Tid = read();
	init();
	Q = read();
//	printf("%d\n", Q);
	for (int i = 1; i <= Q; i++)
	{
		int s = read(), t = read(), ox = read(), oy = read(), K = read();
		if (K == 1) 
		{
			if (!ox && !oy) write(s == t);
			else write(ox && oy ? Dist(s, t) : 1);
		}
		else if (!ox && !oy) write(rank(s, t) <= K);
		else if (!ox) write(query(s, t, s, K, 0));
		else if (!oy) write(query(t, s, t, K, 1));
		else 
		{
			std::vector<int> path = gen(s, t);
			int m = path.size();
			LL ans = m;
			std::vector<int> lim(m);
			for (int i = 0; i < m; i++)
				lim[i] = PT2::find(rtr[path[i]], 1, V, K - 2);
			for (int i = 0, j = 0; i < path.size(); i++)
			{
				for (; j < i; j++) 
				{
					int v = contain(path[j], path[i]) ? ag[path[j + 1]] : a[path[j]];
					if (v >= lim[i]) break;
				}
				ans += i - j;
			}
			std::reverse(path.begin(), path.end());
			std::reverse(lim.begin(), lim.end());
			for (int i = 0, j = 0; i < path.size(); i++)
			{
				for (; j < i; j++) 
				{
					int v = contain(path[j], path[i]) ? ag[path[j + 1]] : a[path[j]];
					if (v >= lim[i]) break;
				}
				ans += i - j;
			}
			write(ans);
		}
	}
	return 0;
}
