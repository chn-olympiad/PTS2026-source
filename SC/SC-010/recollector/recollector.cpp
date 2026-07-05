#include <bits/stdc++.h>
using namespace std;
struct IO {
	IO() {
		freopen("recollector.in", "r", stdin);
		freopen("recollector.out", "w", stdout);
	}
	~IO() {
		fclose(stdin);
		fclose(stdout);
	}
};
IO io;
#define pb emplace_back
typedef long long ll;
// typedef unsigned long long u64;
// typedef __int128_t i128;
// typedef __uint128_t u128;
// struct FastMod {
// 	u128 b; int m;
// 	FastMod() {
// 		m = 998244353;
// 		b = ((u128)1 << 64) / m;
// 	}
// 	template <typename T>
// 	u64 reduce(const T a) const& {
// 		int r = a - (a * b >> 64) * m;
// 		return r >= m ? r - m : r;
// 	}
// 	template <typename T>
// 	friend u64 operator%(T a, const FastMod &z) { return z.reduce(a); }
// 	template <typename T>
// 	friend T& operator%=(T &a, const FastMod &z) { return a = z.reduce(a); }
// } P;
int Tid, T;
const int N = 5e3 + 10, P = 998244353;
// int tC;
ll QPow(ll a, ll b) {
	// tC++;
	ll res = 1;
	for (; b; b >>= 1, a = a * a % P)
		if (b & 1)
			res = res * a % P;
	return res;
}
ll fac[N], ifac[N], inv[N];
void Init() {
	int n = 5e3;
	fac[0] = 1;
	for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % P;
	ifac[n] = QPow(fac[n], P - 2);
	for (int i = n - 1; i >= 0; i--) ifac[i] = ifac[i + 1] * (i + 1) % P;
	for (int i = 1; i <= n; i++) inv[i] = ifac[i] * fac[i - 1] % P;
}
ll fc[N], ifc[N], ivs[N];
void GetInv(int n, int *f) {
	fc[0] = 1;
	for (int i = 1; i <= n; i++) {
		fc[i] = fc[i - 1];
		if (f[i]) (fc[i] *= f[i]) %= P;
	}
	ifc[n] = QPow(fc[n], P - 2);
	for (int i = n - 1; i >= 0; i--) {
		ifc[i] = ifc[i + 1];
		if (f[i + 1]) (ifc[i] *= f[i + 1]) %= P;
	}
	for (int i = 1; i <= n; i++) if (f[i]) ivs[i] = fc[i - 1] * ifc[i] % P;
}
int n;
vector<int> e[N];
int f[N][N], sz[N];
ll ans, g[N], tmp[N], h[N];
void DFS(int u, int ff) {
	int sonC = 0;
	sz[u] = 1;
	for (int v : e[u])
		if (v != ff)
			DFS(v, u), sz[u] += sz[v], sonC++;
	if (!sonC) {
		f[u][1] = 1;
		return;
	}
	for (int i = 0; i <= sz[u]; i++) g[i] = 0;
	g[0] = 1;
	int nowsz = 1;
	for (int v : e[u]) {
		if (v == ff) continue;
		for (int i = 0; i <= nowsz + sz[v]; i++) tmp[i] = 0;
		for (int i = 1; i <= sz[v]; i++) if (f[v][i])
			for (int j = 0; j <= nowsz; j++) {
				// tC++;
				(tmp[i + j] += f[v][i] * g[j]) %= P;
			}
		nowsz += sz[v];
		for (int i = 0; i <= nowsz; i++) g[i] = tmp[i];
	}
	for (int v : e[u]) {
		if (v == ff) continue;
		GetInv(sz[v], f[v]);
		for (int i = 0; i <= sz[u]; i++) tmp[i] = 0;
		int now = -1;
		for (int i = 1; i <= sz[u]; i++) {
			ll val = g[i];
			if (now >= sz[u] - sz[v]) break;
			for (int j = max(0, i - sz[v]); j <= now; j++) if (tmp[j] && f[v][i - j]) {
				// tC++;
				(val += P - tmp[j] * f[v][i - j] % P) %= P;
			}
			if (!f[v][i - now - 1]) continue;
			now++;
			// tmp[now] = val * QPow(f[v][i - now], P - 2) % P;
			tmp[now] = val * ivs[i - now] % P;
		}
		for (int i = 1; i <= sz[v]; i++) if (f[v][i]) {
			for (int j = 0; j <= sz[u] - sz[v]; j++) if (tmp[j]) {
				// tC++;
				ll p = inv[i + j] % P * f[v][i] % P * tmp[j] % P;
				(ans += j * sz[v] * p) %= P;
				f[u][i + 1] = (f[u][i + 1] + i * p) % P;
			}
		}
	}
}
void Solve() {
	// tC = 0;
	memset(f, 0, sizeof (f));
	ans = 0;
	for (int i = 1; i <= n; i++) e[i].clear(), sz[i] = 0;
	scanf("%d", &n);
	for (int i = 1, u, v; i < n; i++) scanf("%d%d", &u, &v), e[u].pb(v), e[v].pb(u);
	DFS(1, 0);
	printf("%lld\n", ans);
	// fprintf(stderr, "%d\n", tC);
}
int main() {
	Init();
	scanf("%d%d", &Tid, &T);
	while (T--) Solve();
	return 0;
}