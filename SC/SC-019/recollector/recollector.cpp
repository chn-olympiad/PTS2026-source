// Go in my style.
// Not afraid to dark.

#include <bits/stdc++.h>
using namespace std;

#define inline __inline__ __attribute__ ((always_inline))

#define ll long long

namespace io {
	int pos;
	inline int read(int &p = pos) {
		static int v; static char c;
		p = 0, v = 1, c = getchar();
		while (!isdigit(c)) {
			if (c == '-') v = -1;
			c = getchar();
		}
		while (isdigit(c)) {
			p = (p << 1) + (p << 3) + (c - 48);
			c = getchar();
		}
		return p = v == 1 ? p : -p;
	}
	inline void write(int x) {
		static int sta[65], top;
		top = 0;
		if (x < 0) putchar('-'), x = -x;
		do {
			sta[++top] = x % 10;
			x /= 10;
		} while (x);
		while (top) putchar(sta[top--] + 48);
	}
}

const int N = 5e3, mod = 998244353;
inline ll &MOD(ll &x) {
	return x >= mod ? (x -= mod) : x;
}
int n;
vector<int> to[N + 5];
int mxl[N + 5], sz[N + 5];
ll f[N + 5][N + 5], tmp[N + 5], pr[N + 5], inv[N + 5];

inline ll power(ll a, int p) {
	static ll res; res = 1;
	while (p > 0) {
		if (p & 1) res = res * a % mod;
		a = a * a % mod, p >>= 1;
	}
	return res;
}

void sol(int u, int father) {
	mxl[u] = 0; sz[u] = 1;
	int son = 0;
	for (int v : to[u])
		if (v != father) {
			sol(v, u);
			if (!son || mxl[u] < mxl[v]) {
				mxl[u] = mxl[v];
				son = v;
			}
			sz[u] += sz[v];
		}
	++mxl[u];
	
	int cnt = 0;
	tmp[0] = 1;
	for (int i = 1; i <= n; ++i) tmp[i] = 0;
	
	for (int v : to[u])
		if (v != father && v != son) {
			for (int i = cnt; i >= 0; --i) {
				for (int j = 1; j <= mxl[v]; ++j)
					(tmp[i + j] += tmp[i] * f[v][j]) %= mod;
				tmp[i] = 0;
			}
			cnt += mxl[v];
		}
	if (son) {
		for (int i = 0; i < mxl[u]; ++i)
			for (int j = 0; j <= cnt; ++j) {
				ll w = f[son][i] * tmp[j] % mod * inv[i + j] % mod * i % mod;
				MOD(f[u][i + 1] += w);
				MOD(pr[son] += w);
			}
		for (int i = cnt; i >= 0; --i) {
			for (int j = 1; j < mxl[u]; ++j)
				(tmp[i + j] += f[son][j] * tmp[i]) %= mod;
			tmp[i] = 0;
		}
		cnt += mxl[u] - 1;
		
		for (int v : to[u])
			if (v != father && v != son) {
				int lw = 0;
				while (f[v][lw] == 0) ++lw;
				ll iv = power(f[v][lw], mod - 2);
				
				for (int i = 1; i <= cnt; ++i) {
					for (int j = lw; j <= mxl[v] && j <= i; ++j)
						MOD(tmp[i] += mod - tmp[i - j] * f[v][j] % mod);
					ll w = tmp[i] * iv % mod;
					tmp[i] = 0;
					if (i >= lw) tmp[i - lw] = w;
				}
				for (int i = 0; i <= cnt - mxl[v]; ++i)
					for (int j = 1; j <= mxl[v]; ++j) {
						ll w = tmp[i] * f[v][j] % mod * inv[i + j] % mod * j % mod;
						MOD(f[u][j + 1] += w);
						MOD(pr[v] += w);
					}
				for (int i = cnt - mxl[v]; i >= 0; --i) {
					for (int j = 1; j <= mxl[v]; ++j)
						(tmp[i + j] += tmp[i] * f[v][j]) %= mod;
					tmp[i] = 0;
				}
			}
	} else
		f[u][1] = 1;
		
//	printf("%d (%d):\n", u, son);
//	for (int i = 1; i <= mxl[u]; ++i)
//		printf("%lld ", f[u][i]); puts("");
}

inline void ARKNIGHTS() {
	io::read(n);
	for (int i = 1; i <= n; ++i) to[i].clear();
	for (int i = 1, u, v; i < n; ++i) {
		io::read(u), io::read(v);
		to[u].emplace_back(v);
		to[v].emplace_back(u);
	}
	for (int i = 1; i <= n; ++i) {
		pr[i] = 0;
		for (int j = 0; j <= n; ++j)
			f[i][j] = 0;
	}
	
	sol(1, 0);
	
	ll ans = 0;
	for (int i = 2; i <= n; ++i) (ans += (ll)(mod + 1 - pr[i]) * sz[i]) %= mod;
	
//	for (int i = 1; i <= n; ++i) printf("[%lld %lld]%c", pr[i], sz[i], " \n"[i == n]);
	
	io::write(ans), putchar('\n');
}

signed main() {
	
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	inv[1] = 1;
	for (int i = 2; i <= N; ++i) inv[i] = inv[i - mod % i] * (mod / i + 1) % mod;
	
	io::read();
	for (int T = io::read(); T--; ) ARKNIGHTS() ;
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/