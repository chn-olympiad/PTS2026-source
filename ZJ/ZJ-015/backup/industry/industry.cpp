#include<bits/stdc++.h>
using namespace std;

namespace MyNamespace {
typedef long long ll;
typedef unsigned long long ull;

namespace {
	inline ll rd() {
		char ch = getchar();
		ll s = 0, w = 1;
		while (!isdigit(ch)) {
			if (ch == '-') w = -1;
			ch = getchar();
		}
		while (isdigit(ch)) {
			s = (s << 3) + (s << 1) + (ch ^ 48);
			ch = getchar();
		}
		return (s * w);
	}
	template<typename T>
	inline void wr(T x) {
		if (x < 0) x = -x, putchar('-');
		if (x > 9) wr(x / 10);
		putchar(x % 10 + 48);
		return;
	}
	inline void wrsp() {}
	template<typename T, typename... Args>
	inline void wrsp(T x, Args... args) { wr(x), putchar(' '), wrsp(args...); }
	inline void wrln() { putchar('\n'); }
	template<typename T>
	inline void wrln(T x) { wr(x), wrln(); }
	template<typename T, typename... Args>
	inline void wrln(T x, Args... args) { wrsp(x), wrln(args...); }
}

namespace {
	#define bug(x) << #x << '=' << (x) << ' '
	#define siz(A) int((A).size())

	template<typename T>
	constexpr inline T& Max(T &x, const T &y) { return x = max(x, y); }
	template<typename T>
	constexpr inline T& Min(T &x, const T &y) { return x = min(x, y); }
}

constexpr int fn = 1e5, flgn = 20;
constexpr int N = fn + 10, lgN = flgn + 3;

int tp;

int n, qn; vector<int> E[N];

namespace Sub1 {
	ull f[N]; int hei[N];
	ull hash_func(ull k) {
		k ^= k << 13;
		k ^= k >> 7;
		k ^= k << 17;
		return k;
	}
	vector<int> son[N];
	int cmp(int x, int y) {
		if (f[x] == f[y]) return 0;
		if (son[x].empty() && son[y].empty()) return 0;
		if (son[x].empty()) return -1;
		if (son[y].empty()) return +1;
		if (hei[x] > hei[y]) return +1;
		if (hei[x] < hei[y]) return -1;
		for (int i = 0; i < min(siz(son[x]), siz(son[y])); ++i) {
			int res = cmp(son[x][i], son[y][i]);
			if (res) return res;
		}
		if (siz(son[x]) == siz(son[y])) return 0;
		else if (siz(son[x]) > siz(son[y])) return +1;
		else return -1;
	}
	void dfs_pre(int x, int fr) {
		f[x] = 1ull, hei[x] = 1;
		son[x].clear();
		for (int v : E[x]) if (v != fr) {
			son[x].push_back(v);
			dfs_pre(v, x);
			f[x] += hash_func(f[v]);
			Max(hei[x], hei[v] + 1);
		}

		sort(son[x].begin(), son[x].end(), [&](int u, int v) -> bool { return cmp(u, v) == +1; });
		// #warning assert
		// for (int i = 0; i < siz(son[x]); ++i) for (int j = i + 1; j < siz(son[x]); ++j) assert(cmp(son[x][i], son[x][j]) != -1);
		return;
	}
	int solve(int s, int t, int r) {
		dfs_pre(s, 0);

		// #warning assert
		// for (int x = 1; x <= n; ++x) assert(cmp(x, x) == 0);

		int rk = 1;
		for (int x = 1; x <= n; ++x) {
			if (x != t && cmp(x, t) == +1) {
				// cerr bug(x);
				++rk;
			}
			if (rk > r) return 0;
		}
		// if (s == 1611 && t == 923) cerr bug(rk) << endl;
		return rk <= r;
	}
	void doit() {
		for (int h = 1; h <= qn; ++h) {
			int s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
			ignore = ox, ignore = oy;
			wrln(solve(s, t, r));
		}
		return;
	}
} // namespace Sub1

namespace Sub2 {
	int gn;
	void doit() {
		gn = 0;
		for (int x = 1; x <= n; ++x) if (siz(E[x]) >= siz(E[gn])) gn = x;

		for (int i = 1; i <= qn; ++i) {
			int s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
			vector<int> U, V;
			if (ox == 0) U.push_back(s);
			else {
				if (s == t) U.push_back(s);
				else if (s == gn || t == gn) U.push_back(s), U.push_back(t);
				else U.push_back(s), U.push_back(t), U.push_back(gn);
			}
			if (oy == 0) V.push_back(t);
			else {
				if (s == t) V.push_back(s);
				else if (s == gn || t == gn) V.push_back(s), V.push_back(t);
				else V.push_back(s), V.push_back(t), V.push_back(gn);
			}
			auto chk = [&](int u, int v) -> bool {
				if (u == v) return r >= 1;
				else if (u == gn) return r >= 2;
				else if (v == gn) return r >= 2;
				else return r >= 3;
			};
			int res = 0;
			for (int u : U) for (int v : V) res += chk(u, v);
			wrln(res);
		}
		return;
	}
} // namespace Sub2

namespace Sub3 {
	int dfn[N], dfn_p, de[N], st[lgN][N];
	inline int get_de_minp(int x, int y) {
		return de[x] < de[y] ? x : y;
	}
	void dfs_pre(int x, int fr) {
		de[x] = de[fr] + 1;
		dfn[x] = ++dfn_p;
		st[0][dfn[x]] = fr;
		for (int v : E[x]) if (v != fr) dfs_pre(v, x);
		return;
	}
	inline int get_lca(int x, int y) {
		if (x == y) return x;
		x = dfn[x], y = dfn[y];
		if (x > y) swap(x, y);
		++x;
		int k = __lg(y - x + 1);
		return get_de_minp(st[k][x], st[k][y - (1 << k) + 1]);
	}
	inline int get_dist(int x, int y) {
		return de[x] + de[y] - de[get_lca(x, y)] * 2 + 1;
	}

	void doit() {
		de[0] = 0, dfn_p = 0, dfs_pre(1, 0);
		for (int j = 1; j <= flgn; ++j) {
			for (int i = 1; i <= n - (1 << j) + 1; ++i) {
				st[j][i] = get_de_minp(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
			}
		}

		for (int h = 1; h <= qn; ++h) {
			int s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
			ignore = r;
			if (ox == 0 && oy == 0) {
				wrln(int(s == t));
			}
			else if (ox == 0 && oy == 1) {
				wrln(1);
			}
			else if (ox == 1 && oy == 0) {
				wrln(1);
			}
			else if (ox == 1 && oy == 1) {
				wrln(get_dist(s, t));
			}
		}
		return;
	}
} // namespace Sub3

// namespace Sub4 {
// 	int fa[N];
// 	int fin[N], fout[N];
// 	void dfs_in(int x, int fr) {
// 		fa[x] = fr;
// 		fin[x] = 1;
// 		for (int v : E[x]) if (v != fr) {
// 			dfs_in(v, x);
// 			Max(fin[x], fin[v] + 1);
// 		}
// 		return;
// 	}
// 	void dfs_out(int x, int fr) {
// 		for (int v : E[x]) if (v != fr) {
// 			int k = fout[x];
// 			for (int u : E[x]) if (u != fr && u != v) Max(k, fin[u] + 1);
// 			fout[v] = k + 1;
// 			dfs_out(v, x);
// 		}
// 		return;
// 	}

// 	int solve(int s, int t) {
// 		if (s == t) return 2 >= 1;
// 		int fs = max(fin[s], fout[s]);
// 		int cnt = 0;
// 		bool fl = 0;
// 		for (int v : E[s]) {
// 			if (v == fa[s]) {
// 				if (fout[v] + 1 == fs) ++cnt;
// 			}
// 			else {
// 				if (fin[v] + 1 == fs) ++cnt;
// 			}
// 			if (v == t) fl = 1;
// 		}
// 		if (!fl) return 0;

// 		int ft;
// 		if (fa[t] == s) ft = fin[t];
// 		else ft = fout[t];
// 		// return ft + 1 == fs;
// 		if (ft + 1 < fs) return 0;

// 		if (cnt >= 2) return Sub1::solve(s, t, 2);
// 		else return ft + 1 == fs;
// 		// return ft + 1 == fs;
// 	}
// 	void doit() {
// 		dfs_in(1, 0);
// 		fout[1] = 1, dfs_out(1, 0);

// 		for (int h = 1; h <= qn; ++h) {
// 			int s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
// 			ignore = ox, ignore = oy, ignore = r;
// 			wrln(solve(s, t));
// 		}
// 		return;
// 	}
// } // namespace Sub4

void NamespaceMain() {
	tp = rd();
	n = rd();
	for (int i = 1; i < n; ++i) {
		int u = rd(), v = rd();
		E[u].push_back(v), E[v].push_back(u);
	}
	qn = rd();

	// #warning Subtask
	// Sub1::doit();
	if (tp == 1) Sub2::doit();
	else if (tp == 2) Sub3::doit();
	// else if (tp >= 3 && tp <= 4) Sub4::doit();
	else Sub1::doit();
	return;
}
}
int main() {
	ignore = freopen("industry.in", "r", stdin);
	ignore = freopen("industry.out", "w", stdout);
	MyNamespace::NamespaceMain();
	return 0;
}