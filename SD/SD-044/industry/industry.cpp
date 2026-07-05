#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define repr(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define perr(i, a, b) for (int i = (a); i > (b); --i)

template <class T1, class T2> inline void ckmx(T1 &a, T2 b) { (a < b) && (a = b, 0); }
template <class T1, class T2> inline void ckmn(T1 &a, T2 b) { (a > b) && (a = b, 0); }

typedef unsigned int us;
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef vector <int> vi;
typedef vector <pii> vpi;
#define pb push_back

int c, n, u, v, m, s, t, o1, o2, r;
vi T[N];
int dep[N], anc[N][20];

template <class T> inline void rd(T &a, int c = 0) {
	while (!isdigit(c = getchar()));
	for (a = 0; isdigit(c); c = getchar()) a = (a << 3) + (a << 1) + (c ^ 48);
}
template <class T> void wrt(T x) {
	if (x > 9) wrt(x / 10);
	putchar(x % 10 ^ 48);
}
void sol1() {
	int rt = 0;
	rep(i, 1, n) if (T[i].size() == n - 1) {
		rt = i; break;
	}
	rd(m);
	while (m--) {
		rd(s), rd(t), rd(o1), rd(o2), rd(r);
		if (s == t) {
			puts("1");
			continue;
		}
		if (s == rt) {
			if (o1 == 0) {
				if (o2 == 0) {
					puts(r >= 2 ? "1" : "0");
				} else {
					puts(r >= 2 ? "2" : "1");
				}
			} else {
				if (o2 == 0) {
					puts(r >= 2 ? "2" : "1");
				} else {
					puts(r >= 2 ? "4" : "2");
				}
			}
		} else if (t == rt) {
			if (o1 == 0) {
				if (o2 == 0) {
					puts(r >= 2 ? "1" : "0");
				} else {
					puts(r >= 2 ? "2" : "1");
				}
			} else {
				if (o2 == 0) {
					puts(r >= 2 ? "2" : "1");
				} else {
					puts(r >= 2 ? "4" : "2");
				}
			}
		} else {
			if (o1 == 0) {
				if (o2 == 0) {
					puts(r >= 3 ? "1" : "0");
				} else {
					cout << min(r, 3) << endl;
				}
			} else {
				if (o2 == 0) {
					cout << min(r, 3) << endl;
				} else {
					puts(r >= 3 ? "9" : r >= 2 ? "7" : "3");
				}
			}
		}
	}
}
void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1, anc[u][0] = fa;
	for (auto v : T[u]) {
		if (v == fa) continue;
		dfs(v, u);
	}
}
int lca(int u, int v) {
	if (dep[u] < dep[v]) swap(u, v);
	per(i, 18, 0) if (dep[anc[u][i]] >= dep[v]) u = anc[u][i];
	if (u == v) return u;
	per(i, 18, 0) if (anc[u][i] != anc[v][i]) u = anc[u][i], v = anc[v][i];
	return anc[u][0];
}
void sol2() {
	rd(m);
	while (m--) {
		rd(s), rd(t), rd(o1), rd(o2), rd(r);
		if (s == t) {
			puts("1");
			continue;
		}
		if (o1 == 0) {
			puts(o2 ? "1" : "0");
		} else {
			if (o2 == 0) puts("1");
			else cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << endl;
		}
	}
}
int ans[N];
struct Thr {
	int v, r, id;
};
vector <Thr> qu1[N], qu2[N];
int mdp[N];

#define ff(x) anc[x][0]

const int N2 = N * 3;

struct node {
	int ch[2], fa, prio, siz;
	vi val;
	#define ch(p) tr[p].ch
	#define fa(p) tr[p].fa
	#define val(p) tr[p].val
	#define prio(p) tr[p].prio 
	#define siz(p) tr[p].siz
} tr[N2];
int rt, tot;

mt19937 rnd(time(0));

vi son[N], son2[N];
int rk[N2];
int bel[N2];

inline int Nw(int vl, int ft) {
	int p = ++tot;
	prio(p) = rnd(), siz(p) = 1, val(p).push_back(vl);
	bel[vl] = p;
	fa(p) = ft;
	return p;
}
inline void pushup(int x) {
	siz(x) = siz(ch(x)[0]) + siz(ch(x)[1]) + val(x).size();
}
int dir(int x) {
	return x == ch(fa(x))[1];
}
int grk(int x, int pas = 0) {
	int R = siz(ch(x)[0]) + val(x).size();
	while (fa(x)) {
		if (dir(x)) R += siz(fa(x)) - siz(x);
		if (pas) cerr << dir(x);
		x = fa(x);
	}
	return R;
}
inline void rotate(int x) {
	int y = fa(x), z = fa(y), w = dir(x);
	ch(y)[w] = ch(x)[!w], ch(x)[!w] = y;
	if (ch(y)[w]) fa(ch(y)[w]) = y;
	if (z) ch(z)[dir(y)] = x;
	fa(y) = x, fa(x) = z, pushup(y), pushup(x);
	if (y == rt) rt = x;
}
int cmp2(int x, int y) {
//	if (x == 23 && y == 17) {
//		grk(bel[x], 1);
////		cerr << endl;
//		grk(bel[y], 1);
////		cerr << endl << grk(bel[x]) << "     " << grk(bel[y]) << "    " << bel[x] << " " << bel[y] << "  " << fa(bel[y]) << "  " << fa(fa(bel[y])) << " " << fa(fa(fa(bel[y]))) << endl;
////		cerr << dir(y) << " " << dir(bel[y]) << "  " << dir(bel[bel[y]]) << endl;
//	}
	x = bel[x], y = bel[y];
	if (!x || !y) {
		cerr << "aa";
	}
	return x == y ? 0 : grk(x) < grk(y) ? -1 : 1;
}
pii jie(int x) {
	if (x <= n) return {x, 1};
	else if (x <= 2 * n) return {x - n, 2};
	return {x - 2 * n, 3};
}
int cmp(int x, int y) {
	auto nd1 = jie(x);
	auto nd2 = jie(y);
	int rx = nd1.first, tx = nd1.second;
	int ry = nd2.first, ty = nd2.second;
	vi &a = tx == 1 ? son[rx] : tx == 2 ? son2[ff(rx)] : son2[rx];
	vi &b = ty == 1 ? son[ry] : ty == 2 ? son2[ff(ry)] : son2[ry];
//	if (x == 34) {
//		cerr << x << "  " << y << "  " << rx << "  " << tx << "  " << ry << "  " << ty << endl; 
//	for (auto v : a) cerr << "  " << v; cerr << endl;
//	for (auto v : b) cerr << "  " << v; cerr << endl;
//	}
	int p = 0, q = 0;
	while (1) {
		if (p < a.size() && tx == 2 && a[p] == rx) { p++; continue; }
		if (q < b.size() && ty == 2 && b[q] == ry) { q++; continue; }
		if (p == a.size() || q == b.size()) break;
//		puts("dfdf");;
		int tt = cmp2(a[p], b[q]);
//		if (x == 34)cerr << a[p] << "  " << b[q] << "   " << p << "  " << q << "   " << tt << endl;
//		puts("fdfd");
		if (!tt) p++, q++;
		else return tt == -1 ? -1 : 1;
	}
	if (p == a.size() && q == b.size()) return 0;
//	if (x == 2 && y == 15) cerr << p << "      " << q << "  " << a.size() << "  " << b.size() << "  " << (p == a.size()) << endl;
	return p == a.size() ? -1 : 1;
}
void insert(int &x, int vl, int ft) {
	if (!x) {
		x = Nw(vl, ft);
		return;
	}
//	puts("aa");
//	cout << vl << "  " << val(x)[0] << endl;
	int dd = cmp(vl, val(x)[0]);
//	if (vl == 34)  cerr << vl << "  " << val(x)[0] << "  " << dd << endl;
//	cout << "  " << dd << endl;
//	puts("bb");
	if (!dd) {
		val(x).push_back(vl);
		bel[vl] = x;
		pushup(x);
		return;
	}
	if (dd == -1) {
		insert(ch(x)[0], vl, x), pushup(x);
//		if (prio(ch(x)[0]) < prio(x)) rotate(ch(x)[0]);
	} else {
		insert(ch(x)[1], vl, x), pushup(x);
//		if (prio(ch(x)[1]) < prio(x)) rotate(ch(x)[1]);
	}
//	cout << x << "  " << ch(x)[0] << "  " << ch(x)[1] << "  " << dd << endl;
}
void dfs2(int u, int fa) {
	for (auto v : T[u]) {
		if (v == fa) continue;
		dfs2(v, u);
		son[u].pb(v);
	}
	sort(son[u].rbegin(), son[u].rend(), cmp2);
//	if (u == 7) {
//		cmp2(19, 21);
////		cerr << bel[19] << "   " << bel[21] << "   " << cmp2(19, 21) << "   " << cmp2(21, 19) << endl; 
//	}
//	cout << u << "  " << tot << "  " << rt << "  " << ch(rt)[0] << "  " << ch(rt)[1] << endl;
	insert(rt, u, 0);
}
void dfs3(int u, int fa) {
	son2[u] = son[u];
	if (u != 1) son2[u].push_back(u + n);
	sort(son2[u].rbegin(), son2[u].rend(), cmp2);
	insert(rt, u + 2 * n, 0);
	for (auto v : T[u]) {
		if (v == fa) continue;
		insert(rt, v + n, 0);
		dfs3(v, u);
	}
}
int ind;
void dfs4(int x) {
	if (!x) return;
	dfs4(ch(x)[0]);
	ind++;
	for (auto y : val(x)) rk[y] = ind;
	dfs4(ch(x)[1]);
}
void sorrr() {
	dfs2(1, 0);
	dfs3(1, 0);
	dfs4(rt);
	cerr << cmp(7, 17) << endl;
//	rep(i, 1, n * 3) cerr << i << "  " << rk[i] << endl;
}

struct Seg {
	int l, r, sm;
	#define l(p) trr[p].l
	#define r(p) trr[p].r
	#define sm(p) trr[p].sm
} trr[N2 << 2];
#define M (l(p) + r(p) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1) 

inline void pushup2(int p) {
	sm(p) = sm(ls) + sm(rs);
}
void build(int p, int l, int r) {
	l(p) = l, r(p) = r;
	if (l == r) return;
	build(ls, l, M), build(rs, M + 1, r);
} 
void modify(int p, int x, int k) {
	if (l(p) == r(p)){
		if (k) sm(p)++;
		else sm(p)--; 
		return;
	}
	modify(x <= M ? ls : rs, x, k), pushup2(p); 
}
int query(int p, int l, int r) {
	if (l > r) return 0;
	if (l <= l(p) && r >= r(p)) return sm(p);
	if (r <= M) return query(ls, l, r);
	if (l > M)  return query(rs, l, r);
	return query(ls, l, r) + query(rs, l ,r);
}
int now[N];
int jmp(int x, int k) {
	per(i, 18, 0) {
		if (k >> i & 1) x = anc[x][i];
	}
	return x;
}
int getver(int u, int v, int lc, int d, int ald) {
	if (dep[u] - dep[lc] + 1 >= d) return jmp(u, d - 1);
	return jmp(v, ald - d);
}
void dfs5(int u, int fa) {
	for (auto nd : qu1[u]) {
		int v = nd.v, r = nd.r, id = nd.id;
//		if (id == 19) {
//			cerr << "aaa" << rk[now[v]] << "   " << now[v] << endl;
//			rep(i, 1, n) {
//				cerr << i << "  " << now[i] << " " << rk[now[i]] << endl;
//			}
//		}
		ans[id] += query(1, rk[now[v]] + 1, 3 * n) + 1 <= r;
	}
	for (auto nd : qu2[u]) {
		int v = nd.v, r = nd.r, id = nd.id;
		int lc = lca(u, v);
		int ds = dep[u] + dep[v] - 2 * dep[lc] + 1;
		int ll = 1, rr = ds;
		while (ll < rr) {
			int mid = (ll + rr + 1) >> 1;
			int x = getver(u, v, lc, mid, ds);
			if (query(1, rk[now[x]] + 1, 3 * n) + 1 <= r) ll = mid;
			else rr = mid - 1;
		}
		ans[id] += ll;
	}
	for (auto v : T[u]) {
		if (v == fa) continue;
		modify(1, rk[now[u]], 0);
		modify(1, rk[now[u] = n + v], 1);
		modify(1, rk[now[v]], 0);
		modify(1, rk[now[v] = v + 2 * n], 1);
		dfs5(v, u);
		modify(1, rk[now[v]], 0);
		modify(1, rk[now[v] = v], 1);
		modify(1, rk[now[u]], 0);
		modify(1, rk[now[u] = u + 2 * n], 1);
	}
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	rd(c), rd(n);
	repr(i, 1, n) {
		rd(u), rd(v);
		T[u].pb(v), T[v].pb(u);
	}
	if (c == 1) return sol1(), 0;
	dfs(1, 0);
	rep(j, 1, 18) rep(i, 1, n) anc[i][j] = anc[anc[i][j - 1]][j - 1];
	if (c == 2) return sol2(), 0; 
	sorrr();
	rd(m);
	rep(i, 1, m) {
		rd(s), rd(t), rd(o1), rd(o2), rd(r);
		if (o1 == 0 && o2 == 0) {
			qu1[s].push_back({t, r, i});
		} else if (o1 == 0 && o2 == 1) {
			qu2[s].push_back({t, r, i});
		} else {
			int lc = lca(s, t);
			if (o2) ans[i] = -(dep[s] + dep[t] - 2 * dep[lc] + 1);
			int x = s;
			while (x != ff(lc)) {
				if (o2) {
					qu2[x].push_back({s, r, i});
					qu2[x].push_back({t, r, i});
				} else qu1[x].push_back({t, r, i});
				x = ff(x);
			}
			x = t;
			while (x != lc) {
				if (o2) {
					qu2[x].push_back({s, r, i});
					qu2[x].push_back({t, r, i});
				} else qu1[x].push_back({t, r, i});
				x = ff(x);
			}
		}
	}
	build(1, 1, 3 * n);
	rep(i, 1, n) modify(1, rk[now[i] = i], 1);
	dfs5(1, 0);
	rep(i, 1, m) wrt(ans[i]), putchar(10);
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/
