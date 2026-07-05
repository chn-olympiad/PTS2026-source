#include <bits/stdc++.h>
#define _for(i,a,b) for (int i = a; i <= b; ++i)
#define for_(i,a,b) for (int i = a; i >= b; --i)
typedef unsigned long long ull;
typedef long double ldb;
typedef long long ll;
typedef double db;
typedef std::pair <int, int> pii;
typedef std::pair <ll, ll> pll;
const int N = 5010, P = 998244353;
const ll inf = 1ll << 60;
namespace IO {
	int rnt () {
		int x = 0, w = 1; char c = getchar ();
		while (!isdigit (c)) { if (c == '-') w = -1; c = getchar (); }
		while (isdigit (c)) x = x * 10 + (c - '0'), c = getchar ();
		return x * w;
	}
}
namespace SOLVE {
	using namespace IO;
	int ID, n, siz[N], ans;
	std::vector <int> G[N];
	int inv[N * 2], mind[N];
	int F[N][N], H[N], W[N];
	int fpow (int a, int b, int ans = 1) {
		for (; b; a = 1ll * a * a % P, b >>= 1)
			if (b & 1) ans = 1ll * ans * a % P;
		return ans;
	}
	void DFS (int u, int fa) {
		mind[u] = n;
		for (auto v : G[u]) if (v != fa)
			DFS (v, u), mind[u] = std::min (mind[u], mind[v]);
		H[0] = 1, siz[u] = 0, ++mind[u];
		if (mind[u] > n) mind[u] = 1;
		int prodf1 = 1, minsum = 0;
		for (auto v : G[u]) if (v != fa) {
			int invx = fpow (F[v][mind[v]], P - 2);
			prodf1 = 1ll * prodf1 * F[v][mind[v]] % P;
			minsum += mind[v];
			_for (i, 0, siz[u] + siz[v]) W[i] = H[i];
			_for (i, 0, siz[u]) {
				_for (j, 1, siz[v] - mind[v])
					W[i + j] = (W[i + j] + 1ll * H[i] * F[v][j + mind[v]] % P * invx) % P;
			}
			_for (i, 0, siz[u] + siz[v]) H[i] = W[i], W[i] = 0;
			siz[u] += siz[v];
		}
		for (auto v : G[u]) if (v != fa) {
			int S = siz[u] - siz[v];
			int invx = fpow (F[v][mind[v]], P - 2);
			_for (i, 0, S) {
				W[i] = H[i];
				_for (j, 1, std::min (i, siz[v] - mind[v]))
					W[i] = (W[i] + P - 1ll * W[i - j] * F[v][j + mind[v]] % P * invx % P) % P;
			}
			_for (j, 0, siz[v]) {
				int Q = 0;
				_for (i, 0, S)
					Q = (Q + 1ll * W[i] * inv[i + j + minsum - mind[v]]) % P;
				Q = 1ll * Q * F[v][j] % P * j % P * prodf1 % P * invx % P;
				ans = (ans + 1ll * Q * S) % P;
				F[u][j + 1] = (F[u][j + 1] + Q) % P;
			}
		}
		_for (i, 0, siz[u]) H[i] = W[i] = 0;
		if (!siz[u]) F[u][1] = 1;
		++siz[u];
		return;
	}
	void In () {
		n = rnt ();
		_for (i, 1, n - 1) {
			int u = rnt (), v = rnt ();
			G[u].emplace_back (v);
			G[v].emplace_back (u);
		}
		return;
	}
	void Solve () {
		inv[0] = inv[1] = 1;
		_for (i, 2, n * 2)
			inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
		ans = 0, DFS (1, 0);
		return;
	}
	void Out () {
		printf ("%d\n", ans);
		_for (i, 1, n) {
			G[i].clear ();
			_for (j, 1, n) F[i][j] = 0;
		}
		return;
	}
}
int main () {
	freopen ("recollector.in", "r", stdin);
	freopen ("recollector.out", "w", stdout);
	SOLVE::ID = IO::rnt ();
	int T = IO::rnt ();
	while (T--) {
		SOLVE::In ();
		SOLVE::Solve ();
		SOLVE::Out ();
	}
	return 0;
} /*

*/