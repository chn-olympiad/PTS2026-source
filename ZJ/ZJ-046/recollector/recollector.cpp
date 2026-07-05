#include <bits/stdc++.h>
#define REP(i, l, r) for (int i = (l); i <= (r); i ++)
#define DEP(i, r, l) for (int i = (r); i >= (l); i --)
#define fi first
#define se second
#define pb emplace_back
#define SZ(x) (int)((x).size())
#define ALL(x) (x).begin(), (x).end()
#define mems(a, v) memset((a), (v), sizeof(a))
#define memc(a, b) memset((a), (b), sizeof(b))
using namespace std;
namespace Milkcat {
	typedef long long LL;
	typedef pair<int, int> pii;
	const int N = 5005, mod = 998244353;
	int n, x, y, iv[N], s[N], d[N]; LL rs, g[N], h[N], f[N][N];
	vector<int> G[N];
	void add(LL &x, LL y) { x += y, (x >= mod) && (x -= mod); }
	LL qpow(LL x, LL y) { LL z = 1; for (; y; x = x * x % mod, y >>= 1) if (y & 1) z = z * x % mod; return z; }
	void dfs(int x, int fa) {
		for (int y : G[x])
			if (y != fa) dfs(y, x);
		int p = 0; s[x] = 1, d[x] = 1e9, g[0] = 1;
		for (int y : G[x]) {
			if (y == fa) continue;
			DEP(i, s[x], 0) {
				REP(j, 1, s[y] - d[y]) add(g[i + j], g[i] * f[y][j + d[y]] % mod);
				g[i] = g[i] * f[y][d[y]] % mod;
			}
			p += d[y], s[x] += s[y], d[x] = min(d[x], d[y] + 1);
		}
		for (int y : G[x]) {
			if (y == fa) continue;
			int m = s[x] - s[y], q = p - d[y], co = qpow(f[y][d[y]], mod - 2);
			REP(i, 0, m - q) {
				h[i] = g[i];
				REP(j, 1, min(i, s[y] - d[y]))
					add(h[i], mod - f[y][j + d[y]] * h[i - j] % mod);
				h[i] = h[i] * co % mod;
				REP(j, d[y], s[y]) {
					LL w = f[y][j] * h[i] % mod * iv[i + j + q] % mod * j % mod;
					add(f[x][j + 1], w), add(rs, mod - w * s[y] % mod);
				}
			}
		}
		REP(i, 0, s[x]) g[i] = 0;
		if (s[x] == 1) f[x][1] = 1, d[x] = 1;
	}
	int main() {
		cin >> n, rs = 0;
		REP(i, 2, n) cin >> x >> y, G[x].pb(y), G[y].pb(x);
		REP(i, 1, n) iv[i] = qpow(i, mod - 2);
		dfs(1, 0);
		REP(i, 2, n) add(rs, s[i]);
		cout << rs << '\n';
		REP(i, 1, n) G[i].clear(), mems(f[i], 0);
		return 0;
	}
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(0);
	int O, T = 1; cin >> O >> T;
	while (T --) Milkcat::main();
	return 0;
}