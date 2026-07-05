#include <bits/stdc++.h>
#define ll unsigned long long
#define ull unsigned long long
#define i128 __int128
#define mid ((l + r) >> 1)
#define lowbit(x) (x & -x)

using namespace std;

namespace Fread {
	constexpr int SIZE = 1 << 20;
	char buf[SIZE], *S, *T;
	inline char getchar() {
		if (S == T) {
			T = (S = buf) + fread(buf, 1, SIZE, stdin);
			if (S == T) return '\n';
		}
		return *S++;
	}
}
namespace Fwrite {
	constexpr int SIZE = 1 << 20;
	char buf[SIZE], *S = buf, *T = buf + SIZE;
	inline void flush() {
		fwrite(buf, 1, S - buf, stdout);
		S = buf;
	}
	inline void putchar(char c) {
		*S++ = c;
		if (S == T) flush();
	}
	struct NTR {
		~NTR() {
			flush();
		}
	} ztr;
}
#define getchar Fread::getchar
#define putchar Fwrite::putchar

inline int read() {
	int x = 0, f = 1;
	char c = getchar();
	while (c < '0' || c > '9') {
		if (c == '-') f = -1;
		c = getchar();
	}
	while (c >= '0' && c <= '9') {
		x = (x << 3) + (x << 1) + (c ^ 48);
		c = getchar();
	}
	return x * f;
}

inline void write(int x) {
	if (x == 0) {
		putchar('0');
		return;
	} else if (x < 0) {
		putchar('-');
		x = -x;
	}
	static int sta[40];
	int top = 0;
	while (x) {
		sta[++top] = x % 10;
		x /= 10;
	}
	while (top) {
		putchar(sta[top--] | 48);
	}
}

constexpr int N = 5005, mod = 998244353;

ll fac[N], inv[N];
void init(int n) {
	fac[0] = inv[1] = 1;
	for (int i = 1; i <= n; ++i) fac[i] = fac[i - 1] * i % mod;
	for (int i = 2; i <= n; ++i) inv[i] = (mod - mod / i) * inv[mod % i] % mod;
}

int C, T, n;
int dep[N], sz[N];
int f[N][N], g[N][N], p[N];
ll ans;

int edge_cnt;
int head[N];
struct Edge {
	int v, nxt;
} e[N << 1];

void add(int u, int v) {
	e[++edge_cnt].nxt = head[u];
	e[edge_cnt].v = v;
	head[u] = edge_cnt;
}

void dfs(int u, int fa) {
	dep[u] = sz[u] = 1;
	vector<int> vec(1);
	for (int i = head[u]; i; i = e[i].nxt) {
		int v = e[i].v;
		if (v == fa) continue;
		vec.push_back(v);
		dfs(v, u);
		sz[u] += sz[v];
		dep[u] = max(dep[u], dep[v] + 1);
	}
	if (sz[u] == 1) {
		f[u][1] = 1;
		return;
	}
	i128 w;
	int m = vec.size() - 1;
	for (int cur = 1; cur <= m; ++cur) {
		int v = vec[cur], mx = 0;
		g[0][0] = p[0] = 1;
		for (int i = 1, lst = 0; i <= m; ++i) {
			if (i == cur) continue;
			mx += dep[vec[i]];
			for (int j = 1; j <= mx; ++j) {
				w = 0;
				for (int k = 1; k <= dep[vec[i]] && k <= j; ++k) {
					w += 1ll * g[lst][j - k] * f[vec[i]][k];
				}
				p[j] = g[i][j] = w % mod;
			}
			lst = i;
		}
		if (m > 1) {
			p[0] = 0;
		}
		for (int i = 1; i <= dep[v]; ++i) { // dep
			w = 0;
			for (int j = 0; j <= mx; ++j) { // sum
				w += p[j] * inv[i + j];
			}
			w = w * i % mod;
			f[u][i + 1] = (f[u][i + 1] + w * f[v][i]) % mod;
			ans = (ans + (mod - w + 1) * sz[v] % mod * f[v][i] % mod) % mod;
		}
		mx = 0;
		for (int i = 1; i <= m; ++i) {
			if (i == cur) continue;
			mx += dep[vec[i]];
			for (int j = 0; j <= mx; ++j) {
				g[i][j] = 0;
			}
		}
		for (int i = 0; i <= mx; ++i) {
			p[i] = 0;
		}
	}
}

void clear() {
	memset(f, 0, sizeof(f));
	ans = 0;
	memset(head, 0, sizeof(head));
	for (; edge_cnt; --edge_cnt) {
		e[edge_cnt].v = e[edge_cnt].nxt = 0;
	}
}

void Solve() {
	clear(); // clear
	n = read();
	for (int i = 1; i < n; ++i) {
		int u, v;
		u = read(), v = read();
		add(u, v);
		add(v, u);
	}
	
	dfs(1, 0);
	
	write(ans), putchar('\n');
}

signed main() {
//	freopen("data.in", "r", stdin);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	init(N - 5);
	
	C = read(), T = read();
	while (T--) {
		Solve();
	}
	
	return 0;
}
//void dfs(int u, int fa) {
//	dep[u] = sz[u] = 1;
//	vector<int> vec(1);
//	for (int i = head[u]; i; i = e[i].nxt) {
//		int v = e[i].v;
//		if (v == fa) continue;
//		vec.push_back(v);
//		dfs(v, u);
//		sz[u] += sz[v];
//		dep[u] = max(dep[u], dep[v] + 1);
//	}
//	if (sz[u] == 1) {
//		f[u][1] = 1;
//		return;
//	}
//	i128 w;
//	int m = vec.size() - 1, mx = 0;
//	pre[0][0] = suf[m + 1][0] = 1;
//	for (int i = 1; i <= m; ++i) {
//		mx += dep[vec[i]];
//		for (int j = 1; j <= mx; ++j) {
//			w = 0;
//			for (int k = 1; k <= dep[vec[i]] && k <= j; ++k) {
//				w += 1ll * pre[i - 1][j - k] * f[vec[i]][k];
//			}
//			pre[i][j] = w % mod;
//			assert(pre[i][j] <= 1e4);
//		}
//	}
////	mx = 0;
////	for (int i = m; i > 0; --i) {
////		mx += dep[vec[i]];
////		for (int j = 1; j <= mx; ++j) {
////			w = 0;
////			for (int k = 1; k <= dep[vec[i]] && k <= j; ++k) {
////				w += 1ll * suf[i + 1][j - k] * f[vec[i]][k];
////			}
////			suf[i][j] = w % mod;
////		}
////	}
//}
