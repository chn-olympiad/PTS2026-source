#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long ll;
constexpr int N = 505;
int C, n, m, k, p;
struct Bitset {
	std::vector<uint64_t> b;
	Bitset(int n) {b.resize((n + 63) >> 6);}
	void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
	void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
	int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
	void operator^=(const Bitset &B) {
		for (size_t i = 0; i < b.size(); i++)
			b[i] ^= B.b[i];
	}
	int count() {
		int r = 0;
		for (size_t i = 0; i < b.size(); i++)
			r += __builtin_popcountll(b[i]);
		return r;
	}
};
std::vector<Bitset> B;
void add(int u, int v) {
	if (u > v)
		swap(u, v);
	B[--u].set(--v);
}
int cp;
vector<int> opr[1000000];
void solve(const std::vector<int> &s) {
	assert(static_cast<int>(s.size()) == k);
	/*
	for (int i = 0; i < s.size(); i++)
		cerr << s[i] << ' ';
	cerr << '\n';
	*/
	Bitset F(n);
	for (int i = 0; i < k; i++) {
		assert(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
		F.set(s[i] - 1);
	}
	for (int i = 0; i < n; i++)
		if (F.ask(i)) {
			F.reset(i);
			B[i] ^= F;
		}
}
inline int calc() {
	int res = 0;
	for (int i = 0; i < n; i++)
		res += B[i].count();
	return res;
}
void init(int c, int T) {
	C = c;
}
vector<int> deg;
struct cmp {
	inline bool operator () (const int x, const int y) const {
		return make_pair(deg[x], x) < make_pair(deg[y], y);
	}
};
mt19937 rd(time(0));
int a[N];
void starmap(int nn, int mm, int kk, int pp, vector<int> u, vector<int> v) {
	n = nn, m = mm, k = kk, p = pp, cp = 0;
    B.assign(n, n);
	vector<vector<int> > g(n + 1, vector<int>(n + 1, 0));
	deg = vector<int>(n + 1, 0);
	for (int i = 0; i < m; i++) {
		g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
		add(u[i], v[i]);
		++deg[u[i]], ++deg[v[i]];
	}
	if (k == 3) {
		set<int, cmp> s;
		int res = m;
		for (int i = 1; i <= n; i++)
			res += (n - 1 - deg[i]) / 2, s.insert(i);
		report(res);
		while (deg[*s.begin()] + 2 < n) {
			int a = *s.begin(), b = 0, c = 0;
			s.erase(s.begin());
			for (int i = 1; i <= n && !c; i++)
				if (i != a && !g[a][i]) {
					if (b)
						c = i;
					else
						b = i;
				}
			s.erase(a), s.erase(b), s.erase(c);
			g[a][b] = g[b][a] = g[a][c] = g[c][a] = 1;
			deg[a] += 2, deg[b] += 1, deg[c] += 1;
			if (g[b][c])
				g[b][c] = g[c][b] = 0, --deg[b], --deg[c];
			else
				g[b][c] = g[c][b] = 1, ++deg[b], ++deg[c];
			invert({a, b, c});
			s.insert(a), s.insert(b), s.insert(c);
		}
		return ;
	}
	for (int i = 1; i <= n; i++)
		a[i] = i;
	long double T = 1e18;
	int cur, pre = m;
	while (T > 1e-4) {
		shuffle(a + 1, a + n + 1, rd);
		vector<int> oo(k);
		for (int i = 0; i < k; i++)
			oo[i] = a[i + 1];
		solve(oo);
		cur = calc();
		long double P = exp((cur - pre) / T);
		if (P * 4294967297 >= rd()) {
			pre = cur;
			if (cp <= p)
				opr[++cp] = oo;
		} else {
			solve(oo);
		}
		assert(calc() == pre);
		T *= 0.997;
	}
	report(pre);
	if (cp <= p) {
		for (int i = 1; i <= cp; i++)
			invert(opr[i]);
	}
}
