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

constexpr int fn = 1e5;
constexpr int N = fn + 10;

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
		else return 0;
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

void NamespaceMain() {
	tp = rd();
	n = rd();
	for (int i = 1; i < n; ++i) {
		int u = rd(), v = rd();
		E[u].push_back(v), E[v].push_back(u);
	}
	qn = rd();

	Sub1::doit();
	return;
}
}
int main() {
	ignore = freopen("industry.in", "r", stdin);
	ignore = freopen("industry.out", "w", stdout);
	MyNamespace::NamespaceMain();
	return 0;
}