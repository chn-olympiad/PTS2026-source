#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

inline int read() {
	int x=0;char ch=getchar();
	while(!isdigit(ch))ch=getchar();
	while(isdigit(ch))x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	return x;
}

int DGT[110];

inline void wrt(ll x) {
	int LEN = 0;
	DGT[1] = 0;
	while (x) {
		DGT[++LEN] = x % 10;
		x /= 10;
	}
	LEN = max(LEN, 1);
	for (int i = LEN; i >= 1; i--) {
		putchar(DGT[i] + '0');
	}
	return;
}

struct node {
	int to;
	int nxt;
} e[200100];

struct ask {
	int S, T;
	int o1, o2;
	int lim;
} d[100100];

int ID;
int n, q, tot;
int head[100100];
int ans[100100];

inline void add(int u, int v) {
	tot++;
	e[tot].to = v;
	e[tot].nxt = head[u];
	head[u] = tot;
	return;
}

int tim;
int dep[100100];
int dfn[100100];
int st_dfn[100100];
int ed_dfn[100100];
int pa[100100];

namespace LCA {
	int mn[20][100100];
	int lg2[100100];
	int pw2[30];
	
	inline int lca(int u, int v) {
		if (u == v) {
			return u;
		}
		u = dfn[u];
		v = dfn[v];
		if (u > v) {
			swap(u, v);
		}
		u++;
		int x = lg2[v - u + 1];
		if (dep[mn[x][u]] < dep[mn[x][v - pw2[x] + 1]]) {
			return mn[x][u];
		} else {
			return mn[x][v - pw2[x] + 1];
		}
	}
	
	inline void init() {
		pw2[0] = 1;
		for (int i = 1; i <= 20; i++) {
			pw2[i] = pw2[i - 1] * 2;
		}
		for (int i = 2; i <= 100000; i++) {
			lg2[i] = lg2[i >> 1] + 1;
		}
		for (int i = 1; i <= 17; i++) {
			for (int j = 1; j + pw2[i] - 1 <= n; j++) {
				if (dep[mn[i - 1][j]] < dep[mn[i - 1][j + pw2[i - 1]]]) {
					mn[i][j] = mn[i - 1][j];
				} else {
					mn[i][j] = mn[i - 1][j + pw2[i - 1]];
				}
			}
		}
		return;
	}
}

void dfs_pre(int u, int fa) {
	pa[u] = fa;
	dfn[u] = ++tim;
	st_dfn[u] = tim;
	LCA::mn[0][tim] = fa;
	dep[u] = dep[fa] + 1;
	for (int i = head[u]; i; i = e[i].nxt) {
		int v = e[i].to;
		if (v == fa) {
			continue;
		}
		dfs_pre(v, u);
	}
	ed_dfn[u] = tim;
	return;
}

namespace Work1 {
	int deg[100100];
	int rt;
	
	inline void work() {
		rt = 1;
		for (int i = 1; i <= n; i++) {
			for (int j = head[i]; j; j = e[j].nxt) {
				deg[i]++;
			}
			if (deg[i] > 1) {
				rt = i;
			}
		}
		for (int i = 1; i <= q; i++) {
			if (d[i].lim <= 0) {
				wrt(0);
				putchar('\n');
				continue;
			}
			if (d[i].S == d[i].T) {
				wrt(1);
				putchar('\n');
				continue;
			}
			if (d[i].S == rt) {
				if (d[i].o1 && d[i].o2) {
					if (d[i].lim >= 2) {
						wrt(4);
					} else {
						wrt(2);
					}
				} else {
					if (d[i].o1 || d[i].o2) {
						if (d[i].lim >= 2) {
							wrt(2);
						} else {
							wrt(1);
						}
					} else {
						if (d[i].lim >= 2) {
							wrt(1);
						} else {
							wrt(0);
						}
					}
				}
				putchar('\n');
				continue;
			}
			if (d[i].T == rt) {
				if (d[i].o1 && d[i].o2) {
					if (d[i].lim >= 2) {
						wrt(4);
					} else {
						wrt(2);
					}
				} else {
					if (d[i].o1 || d[i].o2) {
						if (d[i].lim >= 2) {
							wrt(2);
						} else {
							wrt(1);
						}
					} else {
						if (d[i].lim >= 2) {
							wrt(1);
						} else {
							wrt(0);
						}
					}
				}
				putchar('\n');
				continue;
			}
			if (d[i].o1 && d[i].o2) {
				if (d[i].lim >= 3) {
					wrt(9);
				} else {
					if (d[i].lim >= 2) {
						wrt(7);
					} else {
						wrt(3);
					}
				}
			} else {
				if (d[i].o1 || d[i].o2) {
					if (d[i].lim >= 3) {
						wrt(3);
					} else {
						if (d[i].lim >= 2) {
							wrt(2);
						} else {
							wrt(1);
						}
					}
				} else {
					if (d[i].lim >= 3) {
						wrt(1);
					} else {
						wrt(0);
					}
				}
			}
			putchar('\n');
		}
		return;
	}
}

namespace Work2 {
	inline void work() {
		for (int i = 1; i <= q; i++) {
			if (d[i].S == d[i].T) {
				wrt(1);
				putchar('\n');
				continue;
			}
			if (!d[i].o1 && !d[i].o2) {
				wrt(0);
				putchar('\n');
				continue;
			}
			if (!d[i].o1 || !d[i].o2) {
				wrt(1);
				putchar('\n');
				continue;
			}
			int xx = LCA::lca(d[i].S, d[i].T);
			int ss = dep[d[i].S] + dep[d[i].T] - 2 * dep[xx] + 1;
			wrt(ss);
			putchar('\n');
		}
		return;
	}
}

namespace WorkB {
	int pw2[30];
	int lg2[100100];
	int mx[20][100100];
	vector<int> g[100100];
	
	inline int q_mx(int l, int r) {
		if (l > r) {
			return 0;
		}
		int x = lg2[r - l + 1];
		return max(mx[x][l], mx[x][r - pw2[x] + 1]);
	}
	
	int O;
	int cnt_tot;
	int cnt_leaf;
	bool in[100100];
	bool isl[100100];
	
	inline void ins(int x) {
		if (!O) {
			O = x;
			cnt_tot = cnt_leaf = 1;
			in[x] = 1;
			isl[x] = 1;
			return;
		}
		if (in[x]) {
			return;
		}
		int y = LCA::lca(O, x);
		while (O != y) {
			if (cnt_tot != 1) {
				cnt_leaf -= isl[O];
				isl[O] = 0;
			}
			O = pa[O];
			in[O] = 1;
			isl[O] = 0;
			cnt_tot++;
		}
		isl[x] = 1;
		in[x] = 1;
		cnt_tot++;
		cnt_leaf++;
		if (x == y) {
			cnt_tot--;
			return;
		}
		x = pa[x];
		while (!in[x]) {
			in[x] = 1;
			isl[x] = 0;
			cnt_tot++;
			x = pa[x];
		}
		if (in[x]) {
			cnt_leaf -= isl[x];
			isl[x] = 0;
		}
		return;
	}
	
	int preO;
	int precnt_tot;
	int precnt_leaf;
	bool prein[100100];
	bool preisl[100100];
	int tl;
	int que[200100];
	bool inq[200100];
	
	inline void psh(int x) {
		if (!inq[x]) {
			inq[x] = 1;
			que[++tl] = x;
			prein[x] = in[x];
			preisl[x] = isl[x];
		}
		return;
	}
	
	inline void ins2(int x) {
		if (in[x]) {
			return;
		}
		psh(O);
		int y = LCA::lca(O, x);
		while (O != y) {
			if (cnt_tot != 1) {
				cnt_leaf -= isl[O];
				isl[O] = 0;
			}
			O = pa[O];
			psh(O);
			in[O] = 1;
			isl[O] = 0;
			cnt_tot++;
		}
		psh(x);
		isl[x] = 1;
		in[x] = 1;
		cnt_tot++;
		cnt_leaf++;
		if (x == y) {
			return;
		}
		x = pa[x];
		psh(x);
		while (!in[x]) {
			in[x] = 1;
			isl[x] = 0;
			cnt_tot++;
			x = pa[x];
			psh(x);
		}
		if (in[x]) {
			cnt_leaf -= isl[x];
			isl[x] = 0;
		}
		return;
	}
	
	inline void work() {
		pw2[0] = 1;
		for (int i = 1; i <= 20; i++) {
			pw2[i] = pw2[i - 1] * 2;
		}
		for (int i = 2; i <= 100000; i++) {
			lg2[i] = lg2[i >> 1] + 1;
		}
		for (int i = 1; i <= n; i++) {
			mx[0][dfn[i]] = i;
		}
		for (int i = 1; i <= 17; i++) {
			for (int j = 1; j + pw2[i] - 1 <= n; j++) {
				mx[i][j] = max(mx[i - 1][j], mx[i - 1][j + pw2[i - 1]]);
			}
		}
		for (int i = 1; i <= q; i++) {
			if (!d[i].lim) {
				ans[i] = 0;
				continue;
			}
			if (d[i].S == d[i].T) {
				ans[i] = 1;
				continue;
			}
			int xx = LCA::lca(d[i].S, d[i].T);
			int val = 0;
			if (xx != d[i].T) {
				//~ cout << "@@" << st_dfn[d[i].T] + 1 << " " << ed_dfn[d[i].T] << endl;
				val = q_mx(st_dfn[d[i].T] + 1, ed_dfn[d[i].T]);
			} else {
				int yy = d[i].S;
				while (dep[xx] > dep[d[i].T] + 1) {
					yy = pa[yy];
				}
				val = q_mx(1, dfn[d[i].T] - 1);
				val = max(val, q_mx(dfn[d[i].T] + 1, st_dfn[yy] - 1));
				val = max(val, q_mx(ed_dfn[yy] + 1, n));
			}
			//~ cout << "$$" << i << " " << val << endl;
			g[val].emplace_back(i);
		}
		for (int i = n; i >= 1; i--) {
			for (auto x : g[i]) {
				if (i == n) {
					int y = LCA::lca(d[x].S, d[x].T);
					int z = dep[d[x].S] + dep[d[x].T] - 2 * dep[y] + 1;
					if (z <= d[x].lim) {
						ans[x] = 1;
					} else {
						ans[x] = 0;
					}
				} else {
					preO = O;
					precnt_leaf = cnt_leaf;
					precnt_tot = cnt_tot;
					ins2(d[x].S);
					ins2(d[x].T);
					int y = cnt_tot - cnt_leaf;
					if (isl[d[x].S]) {
						y++;
					}
					if (isl[d[x].T]) {
						y++;
					}
					if (y <= d[x].lim) {
						ans[x] = 1;
					} else {
						ans[x] = 0;
					}
					O = preO;
					cnt_leaf = precnt_leaf;
					cnt_tot = precnt_tot;
					for (int j = 1; j <= tl; j++) {
						in[que[j]] = prein[que[j]];
						isl[que[j]] = preisl[que[j]];
						inq[que[j]] = 0;
						que[j] = 0;
					}
					tl = 0;
				}
			}
			ins(i);
		}
		//~ cout << "!!" << cnt_tot<< " " << cnt_leaf<<endl;
		for (auto x : g[0]) {
			int y = cnt_tot - cnt_leaf;
			if (isl[d[x].S]) {
				y++;
			}
			if (isl[d[x].T]) {
				y++;
			}
			if (y <= d[x].lim) {
				ans[x] = 1;
			} else {
				ans[x] = 0;
			}
		}
		for (int i = 1; i <= q; i++) {
			wrt(ans[i]);
			putchar('\n');
		}
		return;
	}
}

vector<int> g[100100];

int cmp(int u, int v) {
	if (g[u].empty() && g[v].empty()) {
		return 0;
	}
	if (g[u].empty()) {
		return -1;
	}
	if (g[v].empty()) {
		return 1;
	}
	int sz = min(g[u].size(), g[v].size());
	for (int i = 0; i < sz; i++) {
		int xx = cmp(g[u][i], g[v][i]);
		if (xx) {
			return xx;
		}
	}
	if (g[u].size() < g[v].size()) {
		return -1;
	} else {
		if (g[u].size() == g[v].size()) {
			return 0;
		} else {
			return 1;
		}
	}
}

void dfs2(int u, int fa) {
	for (int i = head[u]; i; i = e[i].nxt) {
		int v = e[i].to;
		if (v == fa) {
			continue;
		}
		dfs2(v, u);
		g[u].emplace_back(v);
	}
	if (!g[u].empty()) {
		int sz = g[u].size();
		for (int i = 0; i < sz; i++) {
			int x = i;
			for (int j = i + 1; j < sz; j++) {
				if (cmp(g[u][j], g[u][x]) == 1) {
					x = j;
				}
			}
			swap(g[u][i], g[u][x]);
		}
	}
	return;
}

int SON[100100];
int TL;
int TMP[100100];
int mxd[100100];
int up[100100];

void dfs3(int u, int fa) {
	for (int i = head[u]; i; i = e[i].nxt) {
		int v = e[i].to;
		if (v == fa) {
			continue;
		}
		dfs3(v, u);
		mxd[u] = max(mxd[u], mxd[v]);
	}
	mxd[u]++;
	return;
}

void dfs4(int u, int fa) {
	for (int i = head[u]; i; i = e[i].nxt) {
		int v = e[i].to;
		if (v == fa) {
			continue;
		}
		up[v] = max(up[v], up[u] + 1);
		for (int j = head[u]; j; j = e[j].nxt) {
			int xx = e[j].to;
			if (xx == fa || j == i) {
				continue;
			}
			up[v] = max(up[v], mxd[xx] + 1);
		}
	}
	return;
}

int main() {
	//~ freopen("industry10.in", "r", stdin);
	//~ freopen("industry10.out", "w", stdout);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ID = read();
	n = read();
	for (int i = 1; i < n; i++) {
		int u = read();
		int v = read();
		add(u, v);
		add(v, u);
	}
	q = read();
	for (int i = 1; i <= q; i++) {
		d[i].S = read();
		d[i].T = read();
		d[i].o1 = read();
		d[i].o2 = read();
		d[i].lim = read();
	}
	dfs_pre(1, 0);
	LCA::init();
	if (ID == 1) {
		Work1::work();
		return 0;
	}
	if (ID == 2) {
		Work2::work();
		return 0;
	}
	if (n <= 2000 && q <= 2000 && ID >= 3 && ID <= 11) {
		for (int i = 1; i <= q; i++) {
			for (int j = 1; j <= n; j++) {
				g[j].clear();
			}
			dfs2(d[i].S, 0);
			int rk = 1;
			for (int j = 1; j <= n; j++) {
				if (cmp(j, d[i].T) == 1) {
					rk++;
				}
			}
			if (rk <= d[i].lim) {
				wrt(1);
			} else {
				wrt(0);
			}
			putchar('\n');
		}
		return 0;
	}
	if (ID >= 3 && ID <= 4) {
		dfs2(1, 0);
		SON[1] = g[1][0];
		for (int i = 2; i <= n; i++) {
			if (g[pa[i]][0] != i) {
				SON[i] = pa[i];
			} else {
				if (g[i].empty()) {
					SON[i] = pa[i];
				} else {
					if (SON[pa[i]] == pa[pa[i]]) {
						SON[i] = pa[i];
					}
				}
			}
		}
		for (int i = 1; i <= q; i++) {
			if (d[i].S == d[i].T) {
				wrt(1);
				putchar('\n');
				continue;
			}
			if (pa[d[i].S] != d[i].T && pa[d[i].T] != d[i].S) {
				wrt(0);
				putchar('\n');
				continue;
			}
			if (SON[d[i].S]) {
				if (d[i].T == SON[d[i].S]) {
					wrt(1);
				} else {
					wrt(0);
				}
				putchar('\n');
				continue;
			}
			for (int j = 1; j <= n; j++) {
				g[j].clear();
			}
			dfs2(d[i].S, 0);
			SON[d[i].S] = g[d[i].S][0];
			if (d[i].T == SON[d[i].S]) {
				wrt(1);
			} else {
				wrt(0);
			}
			putchar('\n');
			//~ int rk = 2;
			//~ for (int j = head[d[i].S]; j; j = e[j].nxt) {
				//~ int v = e[j].to;
				//~ if (v == d[i].T) {
					//~ continue;
				//~ }
				//~ if (cmp(v, d[i].T) == 1) {
					//~ rk++;
					//~ break;
				//~ }
			//~ }
			//~ if (rk <= d[i].lim) {
				//~ wrt(1);
			//~ } else {
				//~ wrt(0);
			//~ }
			//~ putchar('\n');
		}
		return 0;
	}
	if (ID >= 3 && ID <= 11) {
		WorkB::work();
		return 0;
	}
	for (int i = 1; i <= q; i++) {
		wrt(0);
		putchar('\n');
	}
	return 0;
}
