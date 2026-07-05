#include <bits/stdc++.h>

//#define debug(...) fprintf(stderr, __VA_ARGS__)

template <typename type>
inline void read(type &x) {
	x = 0; bool flag = false; char ch = getchar();
	while (!isdigit(ch)) flag = ch == '-', ch = getchar();
	while (isdigit(ch)) x = (x << 1) + (x << 3) + (ch & 15), ch = getchar();
	flag ? x = -x : 0;
}
template <typename type>
inline void write(type x, bool mode = 1) {
	x < 0 ? putchar('-'), x = -x : 0; static int stack[35], top(0);
	do stack[++top] = x % 10, x /= 10; while (x);
	while (top) putchar(stack[top--] | 48);
	mode ? putchar('\n') : putchar(' ');
}

using namespace std;

using ull = unsigned long long;

constexpr int MaxN = 5e3 + 10;
constexpr int P = 998244353; 

bool Mbe;

ull qpow(ull a, int b) {
	ull res = 1;
	for (; b; b >>= 1, a = a * a % P)
		if (b & 1) res = res * a % P;
	return res;
}

ull invx[MaxN];

vector <int> G[MaxN];
int n;

inline void link(int u, int v) {
	G[u].emplace_back(v);
	G[v].emplace_back(u);
}

ull f[MaxN][MaxN];
int len[MaxN];
ull pre[MaxN][MaxN], suf[MaxN][MaxN];
int pre_siz[MaxN], suf_siz[MaxN];
int Siz[MaxN];
ull g[MaxN];

int ans;

void dfs0(int u, int par) {
	vector <int> nxt;
	for (auto v : G[u]) if (v != par) {
		nxt.emplace_back(v);
	}
	swap(G[u], nxt);
	for (auto v : G[u]) dfs0(v, u);
}

void dfs(int u) {
	int siz = G[u].size();
	Siz[u] = len[u] = 1;
	if (siz == 0) {
//		debug(" is_leaf %d\n", u);
		f[u][1] = 1;
		ans = (ans + Siz[u]) % P;
		return;
	}
	for (auto v : G[u]) {
		dfs(v);
		len[u] = max(len[u], len[v] + 1);
		Siz[u] += Siz[v];
	}
//	assert(len[u] <= Siz[u]);
	ans = (ans + Siz[u]) % P;
	memcpy(pre[0], f[G[u][0]], (len[G[u][0]] + 1) << 3);
	memcpy(suf[siz - 1], f[G[u].back()], (len[G[u].back()] + 1) << 3);
	
	int Sum = len[G[u][0]];
	pre_siz[0] = Sum;
	for (int idx = 1; idx < siz; idx++) {
		int v = G[u][idx];
		for (int i = 1; i <= Sum; i++) if (pre[idx - 1][i])
			for (int j = 1; j <= len[v]; j++) if (f[v][j])
				g[i + j] = (g[i + j] + 1ull * pre[idx - 1][i] * f[v][j]) % P;
		Sum += len[v];
		pre_siz[idx] = Sum;
		for (int i = 1; i <= Sum; i++)
			pre[idx][i] = g[i], g[i] = 0;
	}
	Sum = len[G[u].back()];
	suf_siz[siz - 1] = Sum;
	for (int idx = siz - 2; idx >= 0; --idx) {
		int v = G[u][idx];
		for (int i = 1; i <= Sum; i++) if (suf[idx + 1][i])
			for (int j = 1; j <= len[v]; j++) if (f[v][j])
				g[i + j] = (g[i + j] + 1ull * suf[idx + 1][i] * f[v][j]) % P;
		Sum += len[v];
		suf_siz[idx] = Sum;
		for (int i = 1; i <= Sum; i++)
			suf[idx][i] = g[i], g[i] = 0;
	}
	
//	debug(" Sum = %d, len[%d] = %d\n", Sum, u, len[u]);
	
	for (int idx = 0; idx < siz; idx++) {
		int v = G[u][idx];
		auto get_L = [&](int y) {
			if (idx == 0) return (ull)(y == 0);
			else return pre[idx - 1][y];
		};
		auto get_R = [&](int y) {
			if (idx == siz - 1) return (ull)(y == 0);
			else return suf[idx + 1][y];
		};
		for (int i = 0; i <= (idx ? pre_siz[idx - 1] : 0); i++) if (get_L(i))
			for (int j = 0; j <= (idx < siz - 1 ? suf_siz[idx + 1] : 0); j++) if (get_R(j))
				g[i + j] = (g[i + j] + 1ull * get_L(i) * get_R(j)) % P;
//		debug(" g[%d -> %d] = ", u, v);
//		for (int i = 1; i <= Sum - len[v]; i++)
//			debug("%llu ", g[i]);
//		debug("\n");
		for (int i = 1; i <= len[v]; i++) if (f[v][i]) {
			for (int j = 0; j <= Sum - len[v]; j++) if (g[j]) {
				ull coef = 1ull * g[j] * f[v][i] % P * i % P * invx[i + j] % P;
				f[u][i + 1] = (f[u][i + 1] + coef) % P;
				ans = (ans + P - coef * Siz[v] % P) % P;
//				debug(" ans -= %llu * %d [i = %d, j = %d]\n", coef, Siz[v], i, j);
			}
		}
		
		for (int i = 0; i <= Sum - len[v]; i++)
			g[i] = 0;
	}
	
//	debug("f[%d] = ", u);
//	for (int i = 1; i <= len[u]; i++)
//		debug("%d ", f[u][i]);
//	debug("\n");
}

void solve() {
	
	ans = 0;
	memset(f, 0, sizeof f);
	memset(g, 0, sizeof g);
	read(n);
	for (int i = 1, u, v; i < n; i++) {
		read(u), read(v);
		link(u, v);
	}
	
	dfs0(1, 0); 
	dfs(1);
	ans = (ans + P - n) % P;
	write(ans);
	for (int i = 1; i <= n; i++)
		G[i].clear();
}

void init(int n) {
	invx[1] = 1;
	for (int i = 2; i <= n; i++)
		invx[i] = (P - P / i) * invx[P % i] % P;
}

bool Men;

signed main() {
	
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	init(MaxN - 1);
	int c, T; 
	read(c), read(T);
	while (T--) solve();
	
//	debug(" mem : %.4lf\n", (double)(&Mbe - &Men) / 1024.0 / 1024.0);
//	debug(" time : %.4lf\n", (double)(clock()) / CLOCKS_PER_SEC);
}
