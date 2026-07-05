#include <bits/stdc++.h>
#define fup(i, l, r) for (int i = (l); i <= (r); i++)
#define fdw(i, l, r) for (int i = (l); i >= (r); i--)
using lld = long long;
const int N = 5e3 + 5, P = 998244353;
int C, T, n, siz[N];
lld ans, inv[N];
std::vector<int> to[N];
lld Qpow(lld a, lld p = P - 2) {
	lld x = 1;
	for (; p; p >>= 1, a = a * a % P)
		if (p & 1) x = x * a % P;
	return x;
}
struct Backpack {
	int vl, vr;
	lld w[N];
	void init() {
		vl = vr = 0;
		memset(w, 0, sizeof w);
	}
	Backpack operator+(const Backpack& b) const {
		Backpack res;
		res.vl = vl + b.vl;
		res.vr = vr + b.vr;
		fup(i, res.vl, res.vr) res.w[i] = 0;
		fup(i, vl, vr) fup(j, b.vl, b.vr)
			(res.w[i + j] += w[i] * b.w[j] % P) %= P;
		return res;
	}
} F[N];
Backpack operator-(Backpack a, const Backpack& b) {
	Backpack res;
	res.vl = a.vl - b.vl;
	res.vr = a.vr - b.vr;
	// fup(i, a.vl, a.vr) printf("%lld ", a.w[i]);
	// printf(" | ");
	// fup(i, b.vl, b.vr) printf("%lld ", b.w[i]);
	// printf(" | ");
	lld iv = Qpow(b.w[b.vl]);
	fup(i, res.vl, res.vr) {
		res.w[i] = a.w[i + b.vl] * iv % P;
		fup(j, b.vl, b.vr)
			(a.w[i + j] -= b.w[j] * res.w[i]) %= P;
	}
	// fup(i, res.vl, res.vr) printf("%lld ", res.w[i]);
	// puts("");
	// fflush(stdout);
	// assert(a.w[a.vr] == 0);
	return res;
}
void DFS(int u, int f) {
	siz[u] = 1;
	int vr = 1, vl = n + 1;
	Backpack H;
	H.vl = H.vr = 0;
	H.w[0] = 1;
	for (int v : to[u]) if (v != f) {
		DFS(v, u);
		vl = std::min(F[v].vl + 1, vl);
		vr = std::max(F[v].vr + 1, vr);
		H = H + F[v];
		siz[u] += siz[v];
	}
	// printf("vr = %d\n", vr);
	for (int v : to[u]) if (v != f) {
		// Backpack G;
		// G.vl = G.vr = 0;
		// G.w[0] = 1;
		// for (int w : to[u]) if (w != v && w != f)
		// 	G = G + F[w];
		Backpack G = H - F[v];
		fup(s, G.vl, G.vr)
			fup(l, F[v].vl, F[v].vr) {
				(ans += G.w[s] * F[v].w[l] % P * s % P * inv[s + l] % P * siz[v] % P) %= P;
				(F[u].w[l + 1] += G.w[s] * F[v].w[l] % P * l % P * inv[s + l] % P) %= P;
			}
	}
	F[u].vl = vl, F[u].vr = vr;
	if (vl > vr) F[u].vl = F[u].vr = 1, F[u].w[1] = 1;
	// printf("vl = %d, vr = %d\n", vl, vr);
	// fup(i, F[u].vl, F[u].vr) printf("F %d %d = %lld\n", u, i, F[u].w[i]);
}
void solve() {
	scanf("%d", &n);
	inv[1] = 1;
	fup(i, 2, n) inv[i] = inv[P % i] * (P - P / i) % P;
	fup(i, 1, n) {
		to[i].resize(0);
		F[i].init();
	}
	fup(i, 1, n - 1) {
		int u, v;
		scanf("%d%d", &u, &v);
		to[u].push_back(v);
		to[v].push_back(u);
	}
	ans = 0;
	DFS(1, 0);
	printf("%lld\n", (ans + P) % P);
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%d%d", &C, &T);
	while (T--) solve();
	fclose(stdin), fclose(stdout);
	return 0;
}