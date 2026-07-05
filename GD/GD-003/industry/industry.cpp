#include <bits/stdc++.h>
#define _rep(i,a,b) for(int i = a; i <= b; ++i)
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
using namespace std;
using ll = long long; using pii = pair<int,int>; using ull = unsigned long long;
int in(void) { int x; scanf("%d", &x); return x; }
int cid;
/*namespace BF {
	const int kN = 6050;
	int n, m;
	vector<int> g[kN];
	int mem[kN][kN], fa[kN], siz[kN], dfn[kN], dfs_clock;
	void dfs1(int u, int f) {
		fa[u] = f, siz[u] = 1, dfn[u] = ++dfs_clock;
		for(auto &v : g[u]) if(v != f) dfs1(v, u), siz[u] += siz[v];	
	}
	int vis[kN];
	vector<int> S[kN];
	bool cmp(int, int); //cmp(a,b) 为 1 代表 a > b 
	void get_son(int x) {
		if(vis[x]) return;
		if(x <= n) {
			for(auto &u : g[x]) if(u != fa[x]) S[x].push_back(u);
		} else if(x <= 2 * n) {
			int v = fa[x - n];
			for(auto &u : g[v]) if(u != x - n) S[x].push_back(u == fa[v] ? v + n : u);
		} else {
			for(auto &u : g[x - 2 * n]) if(u != fa[x - 2 * n]) S[x].push_back(u);
			if(fa[x - 2 * n]) S[x].push_back(x - n);
		}
		sort(S[x].begin(), S[x].end(), cmp), vis[x] = 1;
	}
	bool cmp(int i, int j) {
		if(i == j) return 0;
		if(~mem[i][j]) return mem[i][j];
		// debug("cmp(%d, %d)\n", i, j);
		get_son(i), get_son(j);
		for(int p = 0; p < min(S[i].size(), S[j].size()); ++p) {
			if(cmp(S[i][p], S[j][p])) return mem[i][j] = 1;
			if(cmp(S[j][p], S[i][p])) return mem[i][j] = 0;
		}
		return mem[i][j] = S[i].size() > S[j].size();
	}
	int flg[kN], id[kN];
	void solve(void) {
		n = in();
		_rep(i,2,n) {
			int u = in(), v = in();
			g[u].push_back(v), g[v].push_back(u);
		}
		// debug("test\n");
		memset(mem, -1, sizeof(mem)), dfs1(1, 0);
		vector<int> p(n * 2); iota(p.begin(), p.end(), 1); sort(p.begin(), p.end(), cmp);
		for(auto &u : p) debug("%d ", u); debug("\n");
		m = in();
		_rep(i,1,m) {
			int s = in(), t = in(), r; in(), in(), r = in();
			memset(flg, 0, sizeof(flg));
			int u = s;
			while(u > 1) {
				flg[fa[u]] = u;
				u = fa[u];
			}
			int rk = 1;
			_rep(j,1,n) {
				if(j == s) id[j] = j + 2 * n;
				else if(flg[j]) id[j] = flg[j] + n;
				else id[j] = j;
			}
			_rep(j,1,n) if(j != t) rk += cmp(id[j], id[t]);
			printf("%d\n", rk <= r ? 1 : 0);
		}
	}
}*/
namespace B00 {
	const int kN = 300050;
	int n, m;
	vector<int> g[kN];
	int tfa[kN], siz[kN], dfn[kN], dfs_clock;
	void dfs1(int u, int f) {
		tfa[u] = f, siz[u] = 1, dfn[u] = ++dfs_clock;
		for(auto &v : g[u]) if(v != f) dfs1(v, u), siz[u] += siz[v];	
	}
	mt19937 engine;
	int B[kN], BC[kN]; inline int find(int u) { while(u ^ B[u]) u = B[u] = B[B[u]]; return u; }
	int ch[kN][2], fa[kN]; ull vl[kN], vr[kN], rk[kN]; unsigned rnd[kN];
	int rt; 
	vector<int> S[kN];
	inline void get_son(int x) {
		if(x <= n) {
			for(auto &u : g[x]) if(u != tfa[x]) S[x].push_back(u);
		} else if(x <= 2 * n) {
			int v = tfa[x - n];
			for(auto &u : g[v]) if(u != x - n) S[x].push_back(u == tfa[v] ? v + n : u);
		} else {
			for(auto &u : g[x - 2 * n]) if(u != tfa[x - 2 * n]) S[x].push_back(u);
			if(tfa[x - 2 * n]) S[x].push_back(x - n);
		}
	}
	inline bool cmp_rk(int i, int j) { return rk[find(i)] > rk[find(j)]; }
	bool cmp(int i, int j) {
		for(int p = 0; p < min(S[i].size(), S[j].size()); ++p) {
			if(cmp_rk(S[i][p], S[j][p])) return 1;
			if(cmp_rk(S[j][p], S[i][p])) return 0;
		}
		return S[i].size() > S[j].size();
	}
	void rebuild(int x) {
		if(!x) return;
		int y = fa[x];
		if(x == ch[y][0]) vl[x] = vl[y], vr[x] = rk[y];
		else if(x == ch[y][1]) vl[x] = rk[y] + 1, vr[x] = vr[y];
		else assert(!y), vl[x] = 0, vr[x] = 1ull << 63;
		rk[x] = (vl[x] + vr[x]) >> 1;
		rebuild(ch[x][0]), rebuild(ch[x][1]);
	}
	void rotate(int &x, int d) {
		int y = ch[x][d]; fa[y] = fa[x];
		ch[x][d] = ch[y][d ^ 1], fa[ch[y][d ^ 1]] = x;
		ch[y][d ^ 1] = x, fa[x] = y;
		x = y;
	}
	void insert(int &x, int y, int f) {
		if(!x) { x = y, fa[x] = f; return; }
		if(cmp(x, y)) { 
			insert(ch[x][0], y, x);
			if(rnd[ch[x][0]] > rnd[x]) rotate(x, 0);
		} else if(cmp(y, x)) {
			insert(ch[x][1], y, x);
			if(rnd[ch[x][1]] > rnd[x]) rotate(x, 1);
		} else {
			B[y] = x; //debug("%d = %d\n", x, y);
		}
	}
	void insert(int y) {
		// debug("insert %d(%d)\n", y, S[y].size());
		sort(S[y].begin(), S[y].end(), cmp_rk);
		insert(rt, y, 0);
		if(B[y] == y) rebuild(y);
	}
	void dfs2(int u) { for(auto &v : g[u]) if(v != tfa[u]) dfs2(v); insert(u); }
	void dfs3(int u) { insert(u + n); for(auto &v : g[u]) if(v != tfa[u]) dfs3(v); }
	int id[kN], pid[kN], gx[kN];
	void solve(void) {
		n = in();
		_rep(i,2,n) {
			int u = in(), v = in();
			g[u].push_back(v), g[v].push_back(u);
		}
		dfs1(1, 0);
		_rep(i,1,n * 3) get_son(i), B[i] = i, rnd[i] = engine();
		dfs2(1);
		dfs3(1);
		_rep(i,2 * n + 1,3 * n) insert(i);
		vector<int> p; _rep(i,1,3 * n) if(B[i] == i) p.push_back(i); 
		_rep(i,1,n) ++BC[find(i)];
		sort(p.begin(), p.end(), cmp_rk);
		int pre = 0;
		for(auto &u : p) gx[u] = pre, pre += BC[u];
		m = in();
		_rep(i,1,m) {
			int s = in(), t = in(), r; in(), in(), r = in();
			int u = s;
			vector<int> C;
			while(u > 1) id[tfa[u]] = u + n, u = tfa[u], C.push_back(u);
			id[s] = s + 2 * n; C.push_back(s);
			int T = find(id[t] ? id[t] : t);
			int rk = gx[T] + 1;
			for(auto &u : C) if(u != t) {
				rk -= cmp_rk(u, T);
				rk += cmp_rk(id[u], T);
			}
			for(auto &u : C) id[u] = 0;
			printf("%d\n", rk <= r ? 1 : 0);
		}
	}
}
namespace SUB1 {
	int n, m;
	void solve(void) {
		n = in();
		vector<pii> E;
		_rep(i,2,n) {
			int u = in(), v = in();
			E.emplace_back(u, v);
		}
		int rt = 0;
		for(auto &[u, v] : E) if(rt != u) rt = v;
		m = in();
		_rep(i,1,m) {
			int s = in(), t = in(), ox = in(), oy = in(), r = in();
			vector<int> X, Y;
			if(ox) {
				if(s == t) X = {s};
				else if(s == rt || t == rt) X = {s, t};
				else X = {s, t, rt};
			} else X = {s};
			if(oy) {
				if(s == t) Y = {s};
				else if(s == rt || t == rt) Y = {s, t};
				else Y = {s, t, rt};
			} else Y = {t};
			int ans = 0;
			for(auto x : X) for(auto y : Y) {
				int rk = 0;
				if(x == rt) {
					if(y == rt) rk = 1;
					else rk = 2;
				} else {
					if(y == x) rk = 1;
					else if(y == rt) rk = 2;
					else rk = 3;
				}
				ans += rk <= r;
			}
			printf("%d\n", ans);
		}
	}
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	// auto TST = chrono::system_clock::now();
	cid = in();
	if(cid == 1) {
		SUB1::solve();
		return 0;
	}
	if(3 <= cid && cid <= 11) {
		B00::solve();
	// chrono::duration<double> tot=chrono::system_clock::now()-TST;
	// cerr<<tot.count()<<endl;
		return 0;
	}
	// if(5 <= cid && cid <= 8) {
	// 	BF::solve();
	// 	return 0;
	// }	
	return 0;
}