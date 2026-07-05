#include <bits/stdc++.h>
using namespace std;
char *p1, *p2, buf[1 << 20];
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), p1 == p2) ? EOF : *p1 ++)
template <typename T> inline void read(T &u) {
	u = 0; bool fl = 0; char c = gc();
	while (!isdigit(c)) fl |= c == '-', c = gc();
	while (isdigit(c)) u = (u << 3) + (u << 1) + (c ^ 48), c = gc();
	if (fl) u = ~(u - 1);
}
template <typename T> inline void write(T u) {
	static int stk[40], top = 0; if (u < 0) putchar('-'), u = ~(u - 1);
	while (u) stk[++ top] = u % 10, u /= 10;
	if (!top) putchar('0');
	while (top) putchar(stk[top --] ^ 48);
	return putchar('\n'), void();
}
#define lowbit(i) (i & (-i))
#define eb emplace_back
typedef unsigned long long ull;
typedef long long ll;
#define mod 998244353
const int N = 5005;
inline void ad(int &u, int v) { if ((u += v) >= mod) u -= mod;}
int g[N][N], F[N][N], n, l[N], r[N], L[N], R[N], h[N], dfn[N], w[N], num, siz[N];
int inv[N];
vector <int > G[N];
inline void add(int u, int v) { G[u].eb(v), G[v].eb(u);}
inline int quick_power(int u, int v) { int res = 1; while (v) { if (v & 1) res = 1ll * res * u % mod; u = 1ll * u * u % mod; v >>= 1;} return res;}
inline void dfs(int u, int f) {
	dfn[u] = ++ num, siz[u] = 1;
	F[u][1] = 1, L[u] = n + 1, R[u] = 0;
	g[u][0] = 1, l[u] = 0, r[u] = 0;
	int sum = 1;
	for (auto v : G[u]) if (v != f) {
		dfs(v, u); // sum = 1ll * sum * F[v][L[v]] % mod;
		siz[u] += siz[v];
		for (int i = r[u]; i >= l[u]; -- i) {
			for (int j = L[v]; j <= R[v]; ++ j)
				ad(g[u][i + j], 1ll * g[u][i] * F[v][j] % mod);
			g[u][i] = 0;
		}
		l[u] += L[v], r[u] += R[v];
	}
	for (auto v : G[u]) if (v != f) {
		memset(h, 0, (n + 1) << 2);
		for (int i = l[u]; i <= r[u]; ++ i) h[i] = g[u][i];
		int res = 0;
		if (L[v] == R[v]) {
			for (int i = l[u]; i <= r[u]; ++ i) {
				L[u] = min(L[u], L[v] + 1), R[u] = max(R[u], L[v] + 1);
				ad(F[u][L[v] + 1], 1ll * g[u][i] * L[v] % mod * inv[i] % mod);
				ad(res, 1ll * g[u][i] * L[v] % mod * inv[i] % mod);
			}
		} else {
			// cerr << "chk: " << sum << ' ' << F[v][L[v]] << '\n';
			int Inv = quick_power(F[v][L[v]], mod - 2);
			h[l[u] - L[v]] = 1ll * sum * Inv % mod;
			for (int i = l[u] - L[v]; i <= r[u] - R[v]; ++ i) {
				h[i] = 1ll * h[i + L[v]] * Inv % mod;
				for (int j = L[v]; j <= R[v]; ++ j) {
					L[u] = min(L[u], j + 1), R[u] = max(R[u], j + 1);
					ad(F[u][j + 1], 1ll * h[i] * F[v][j] % mod * j % mod * inv[i + j] % mod);
					ad(res , 1ll * h[i] * F[v][j] % mod * j % mod * inv[i + j] % mod);
					ad(h[i + j], mod - 1ll * h[i] * F[v][j] % mod);
				}
			}
		}
		ad(w[dfn[v]], mod + 1 - res), ad(w[dfn[v] + siz[v]], res - 1);
	}
	if (L[u] > R[u]) L[u] = R[u] = 1;
}
inline void solve() {
	read(n);
	for (int i = 1, u, v; i < n; ++ i) read(u), read(v), add(u, v);
	dfs(1, 0);
	for (int i = 1; i <= n; ++ i) ad(w[i], w[i - 1]);
	int ans = 0;
	for (int i = 1; i <= n; ++ i) {
		// cerr << i << ' ' << w[i] << '\n';
		ad(ans, w[i]);
	}
	write(ans);
	memset(F, 0, sizeof F);
	memset(g, 0, sizeof g);
	memset(w, 0, sizeof w);
	num = 0;
	for (int i = 1; i <= n; ++ i) vector <int>().swap(G[i]);
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	for (int i = 0; i <= N - 5; ++ i) inv[i] = quick_power(i, mod - 2);
	int c, T; read(c), read(T); while (T --) solve();
}