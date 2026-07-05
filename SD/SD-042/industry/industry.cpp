#include <bits/stdc++.h>

#define debug(...) fprintf(stderr, __VA_ARGS__)

template <typename type>
inline void read(type &x) {
	x = 0; bool flag = false; char ch = getchar();
	while (!isdigit(ch)) flag = ch == '-', ch = getchar();
	while (isdigit(ch)) x = (x << 1) + (x << 3) + (ch & 15), ch = getchar();
	flag ? x = -x : 0;
}
template <typename type>
inline void write(type x, bool mode = 1) {
	x < 0 ? putchar('-'), x = -x : 0; static int stack[33], top(0);
	do stack[++top] = x % 10, x /= 10; while (x);
	while (top) putchar(stack[top--] | 48);
	mode ? putchar('\n') : putchar(' ');
}

using namespace std;

constexpr int MaxN = 1e5 + 10;

int n, m;
vector <int> G[MaxN];
int f[MaxN], g[MaxN];
int dfn[MaxN], rk[MaxN], siz[MaxN], tim = 0;
int dep[MaxN], fa[MaxN];
int top[MaxN], son[MaxN];

void dfs1(int u, int par) {
	fa[u] = par;
	siz[u] = 1;
	dfn[u] = ++ tim;
	rk[tim] = u;
	dep[u] = dep[par] + 1;
	for (auto v : G[u]) if (v != par) {
		dfs1(v, u);
		f[u] = max(f[u], f[v] + 1);
		siz[u] += siz[v];
		if (siz[v] > siz[son[u]])
			son[u] = v;
	}
}
void dfs2(int u, int par) {
	int fir = -1e9, sec = -1e9, pos = -1e9;
	for (auto v : G[u]) if (v != par) {
		if (f[v] > fir) {
			sec = fir;
			fir = f[v], pos = v;
		} else if (f[v] > sec) {
			sec = f[v];
		}
	}
//	debug(" dfs %d, fir = %d, sec = %d, pos = %d\n", u, fir, sec, pos);
	for (auto v : G[u]) if (v != par) {
		g[v] = (v == pos ? sec : fir) + 2;
		g[v] = max(g[v], g[u] + 1);
		dfs2(v, u);
	}
}
void dfs3(int u, int t) {
	top[u] = t;
	if (son[u]) dfs3(son[u], t);
	for (auto v : G[u]) if (v != fa[u] && v != son[u]) {
		dfs3(v, v);
	}
}

int lca(int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap(x, y);
		x = fa[top[x]];
	}
	if (dep[x] > dep[y]) swap(x, y);
	return x;
}

int dist(int x, int y) {
	return dep[x] + dep[y] - 2 * dep[lca(x, y)];
}

bool in_range(int x, int l, int r) {
	return l <= x && x <= r;
}

int get(int x, int y) { // root = x, query y
	if (in_range(dfn[y], dfn[x], dfn[x] + siz[x] - 1))
		return f[y];
	return g[y];
}

namespace Subtask1 {
	
	
	int rt;
	
	vector <int> get_list(int x, int y) {
		vector <int> res;
		if (x != rt && y != rt) {
			if (x != y) {
				res.emplace_back(x);
				res.emplace_back(rt);
				res.emplace_back(y);
			} else {
				res.emplace_back(x);
			}
		} else if (x != rt && y == rt) {
			res.emplace_back(rt);
			res.emplace_back(x);
		} else if (x == rt && y != rt) {
			res.emplace_back(rt);
			res.emplace_back(y);
		} else if (x == rt && y == rt) {
			res.emplace_back(rt);
		}
		return res;
	}
	
	void solve() {
		for (int i = 1; i <= n; i++)
			if ((int)G[i].size() == n - 1) rt = i;	
		while (m--) {
			int s, t, ox, oy, r;
			read(s), read(t), read(ox), read(oy), read(r);
			auto f = [&](int x, int y) {
				if (x == y) return 1;
				if (x == rt) {
					return 2;
				} else {
					if (y == rt) return 2;
					return 3;
				}
			};
			
			vector <int> L, R;
			L = ox == 0 ? get_list(s, s) : get_list(s, t);
			R = oy == 0 ? get_list(t, t) : get_list(s, t);
			int res = 0;
			for (auto x : L) for (auto y : R)
				res += (f(x, y) <= r);
			write(res);
		}
	} 
}

namespace Subtask2 {
	
	void solve() {
		while (m--) {
			int s, t, ox, oy, r;
			read(s), read(t), read(ox), read(oy), read(r);
			if (ox == 0 && oy == 0) {
				write((s == t));
			} else if (ox == 0 && oy == 1) {
				write(1);
			} else if (ox == 1 && oy == 0) {
				write(1);
			} else if (ox == 1 && oy == 1) {
				write(dist(s, t) + 1);
			} 
		}
	}
}

namespace Subtask3_11 {
	
	#define lowbit(x) ((x) & -(x))
	int tr[MaxN];
	void update(int pos, int x) {
		++ pos;
//		debug(" update (%d, %d)\n", pos, x);
		for (; pos; pos -= lowbit(pos))
			tr[pos] += x;
	}
	int query(int pos) {
		++ pos;
		int res = 0;
		for (; pos <= n + 5; pos += lowbit(pos))
			res += tr[pos];
		return res;
	}
	
	struct Query {
		int y, r, idx;
	};
	
	vector <Query> ques[MaxN];
	int res[MaxN];
	
	int now[MaxN];
	
	struct bst {
		vector <int> s;
		void ins(int x) {
			s.insert(lower_bound(s.begin(), s.end(), x), x);
		}
		void del(int x) {
			s.erase(lower_bound(s.begin(), s.end(), x));
		}
		int query(int x) {
			auto it = upper_bound(s.begin(), s.end(), x);
			return s.size() - (it - s.begin());
		}
	} vec[MaxN];
	
	void dfs(int u, int par) {
//		debug(" dfs %d\n", u);
//		debug(" now[] = ");
//		for (int i = 1; i <= n; i++)
//			debug("%d ", now[i]);
//		debug("\n");
		for (auto Q : ques[u]) {
			int y = Q.y, r = Q.r, idx = Q.idx;
//			int ans = 0;
//			for (int i = 1; i <= n; i++) ans += now[i] > now[y];
//			ans ++;
//			debug(" vec[%d].query(%d) = %d\n", now[y], siz[y], vec[now[y]].query(siz[y]));
//			for (auto i : vec[now[y]].s) debug("%d ", i);
			int ans = query(now[y] + 1) + 1 + vec[now[y]].query(siz[y]);
			if (ans <= r) res[idx] ++;
		}
		update(now[u], -1);
		int tem = now[u];
		for (auto v : G[u]) if (v != par) {
//			debug(" ! %d -> %d\n", u, v);
			update(f[v], -1);
			update(max(f[v], g[v]), 1);
			vec[now[v]].del(siz[v]);
			now[v] = max(f[v], g[v]);
			vec[now[v]].ins(siz[v]);
			update(g[v] - 1, 1);
			vec[now[u]].del(siz[u]);
			now[u] = g[v] - 1;
			vec[now[u]].ins(siz[u]);
			dfs(v, u);
			update(max(f[v], g[v]), -1);
			update(f[v], 1);
			vec[now[v]].del(siz[v]);
			now[v] = f[v];
			vec[now[v]].ins(siz[v]);
			update(g[v] - 1, -1);
		}
		update(tem, 1);
		vec[now[u]].del(siz[u]);
		now[u] = tem;
		vec[now[u]].ins(siz[u]);
//		debug(" end dfs %d\n", u);
	}
	
	void solve() {
		
//		debug("f[] = ");
//		for (int i = 1; i <= n; i++)
//			debug("%d ", f[i]);
//		debug("\n");
//		debug("g[] = ");
//		for (int i = 1; i <= n; i++)
//			debug("%d ", g[i]);
//		debug("\n");
		
		for (int i = 1; i <= m; i++) {
			int s, t, ox, oy, r;
			read(s), read(t), read(ox), read(oy), read(r);
			ques[s].push_back({t, r, i});
		}
		
		for (int i = 1; i <= n; i++) {
			update(f[i], 1), now[i] = f[i];
			vec[f[i]].ins(siz[i]);
		}
		dfs(1, 0);
		
//		debug(" now[] = ");
//		for (int i = 1; i <= n; i++)
//			debug("%d ", now[i]);
//		debug("\n");
		
		
		for (int i = 1; i <= m; i++)
			write(res[i]);
	}
}

signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
//	freopen("industry13.in", "r", stdin);
//	freopen("industry13.out", "w", stdout);
	int cid;
	read(cid), read(n);
	for (int i = 1, u, v; i < n; i++) {
		read(u), read(v);
		G[u].emplace_back(v);
		G[v].emplace_back(u);
	}
	read(m);
	dfs1(1, 0);
//	debug("f[] = ");
//	for (int i = 1; i <= n; i++)
//		debug("%d ", f[i]);
//	debug("\n");
	dfs2(1, 0);
	dfs3(1, 1);
	
	if (cid == 1) {
		Subtask1::solve();	
	} else if (cid == 2) {
		Subtask2::solve();
	} else if (in_range(cid, 3, 11)) {
		Subtask3_11::solve();
	}
}

//13 20 0 0 5
