// Vanity Overriding Wisdom.

#include <bits/stdc++.h>
using std::cin; using std::cout;
using std::cerr; using std::endl;
using std::min; using std::max;
using std::vector; using std::sort;

using ll = long long;
using u32 = uint32_t;
using u64 = uint64_t;

namespace FastIO {
	int fastio_digit[67], fastio_len = 0;
	template <typename T> inline T read() { T x = 0; int w = 0, ch = getchar(); while (!isdigit(ch)) w |= (ch == '-'), ch = getchar(); while (isdigit(ch)) x = (x * 10) + (ch ^ '0'), ch = getchar(); return w ? -x : x; }
	template <typename T> inline void write(T x) { do fastio_digit[++fastio_len] = (x % 10), x /= 10; while (x != 0); while (fastio_len > 0) putchar(fastio_digit[fastio_len--] ^ '0'); }
	template <typename T> inline void print(T x) { if (x < 0) putchar('-'), x = -x; write<T>(x); }
	template <typename T> inline void print(T x, char end) { print<T>(x), putchar(end); }
}; using namespace FastIO;

constexpr u32 MOD = 998'244'353;
inline u32 redc(u32 x) { return min(x, x - MOD); }
inline void madd(u32 &x, u32 y) { x = redc(x + y); }
inline void msub(u32 &x, u32 y) { x = redc(x + MOD - y); }
inline u32 qpow(u32 a, u32 x) {
	u32 res = 1; for (; x; x >>= 1, a = (u64)a * a % MOD) if (x & 1) res = (u64)res * a % MOD; return res;
}

#define MAXN 5005
std::vector<int> e[MAXN];
u32 inv[MAXN], res = 0;
u32 f[MAXN][MAXN]; int sz[MAXN];

u32 g[MAXN][MAXN], h[2][MAXN];
void dfs(int u, int fa = 0) {
	for (auto it = e[u].begin(); it != e[u].end(); ++it) 
		if ((*it) == fa) { e[u].erase(it); break; }
	int c = (int)e[u].size();
	if (c == 0) { sz[u] = 1, f[u][1] = 1; return; }
	sz[u] = 0;
	for (int v : e[u]) 
		dfs(v, u), sz[u] += sz[v];
	madd(res, sz[u]);
	for (int x = 0; x <= sz[u]; ++x) g[0][x] = inv[x];
	for (int x = 0; x <= sz[u] + 1; ++x) f[u][x] = 0;
	for (int i = 0, v, sv, sr = sz[u]; i < c; ++i) {
		v = e[u][i], sv = sz[v], sr -= sv;
		for (int pp = 0; pp <= sr; ++pp) g[i + 1][pp] = 0;
		for (int p = 1; p <= sv; ++p) if (f[v][p] != 0) 
			for (int q = 0; q <= sr; ++q) 
				madd(g[i + 1][q], (u64)g[i][q + p] * f[v][p] % MOD);
	}
	auto hlst = h[0], hnow = h[1];
	hlst[0] = 1;
	for (int i = c - 1, v, sv, sr = 0; ~i; --i) {
		v = e[u][i], sv = sz[v];
		for (int pp = 0; pp <= sv + sr; ++pp) hnow[pp] = 0;
		for (int p = 1; p <= sv; ++p) if (f[v][p] != 0) 
			for (int q = 0; q <= sr; ++q) if (hlst[q] != 0) {
				u32 coef1 = (u64)hlst[q] * f[v][p] % MOD;
				u32 coef2 = (u64)coef1 * g[i][p + q] % MOD * p % MOD;
				madd(hnow[p + q], coef1), madd(f[u][p + 1], coef2);
				msub(res, (u64)coef2 * sz[v] % MOD);
		}
		sr += sv, std::swap(hlst, hnow);
	}
	++sz[u];
	// ll sum = 0;
	// for (int i = 1; i <= sz[u]; ++i) 
		// cerr << "dp(" << u << ", " << i << ") = " << f[u][i] << endl;
	// for (int i = 1; i <= sz[u]; ++i) sum += f[u][i];
	// cerr << "sum = " << (sum % MOD) << endl;
}
void solve() {
	int n = read<int>();
	for (int i = 1; i <= n; ++i) e[i].clear();
	for (int i = 1, u, v; i < n; ++i) {
		u = read<int>(), v = read<int>();
		e[u].push_back(v), e[v].push_back(u);
	}
	inv[1] = 1;
	for (int i = 2; i <= n; ++i) {
		inv[i] = qpow(i, MOD - 2); // (MOD - MOD / inv[MOD % i]);
		// cerr << "inv " << i << " = " << inv[i] << endl;
	}
	res = 0, dfs(1, 0), print<u32>(res, '\n');
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c = read<int>(), t = read<int>();
	while (t--) solve();
	return 0;
}
