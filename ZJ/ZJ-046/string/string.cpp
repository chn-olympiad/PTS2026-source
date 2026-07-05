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
	const int N = 2005, M = 155, P = 85;
	struct { int v, p, q; } nx[N][2];
	int n, k, m, ct, tp, tq, tr, sm[N], b[N * 10]; string s;
	bitset<N> f[M][P][2], g[M][P][2], h[N][M][2];
	int main() {
		cin >> n >> k >> s, m = ct = 0;
		REP(i, 1, n) {
			string t;
			REP(j, i, n) t += s[j - 1], ct += (t < s);
		}
		if (ct > k) { cout << "Impossible\n"; return 0; }
		REP(i, 0, n) REP(x, 0, 1) {
			nx[i][x] = {0, 0, 0}, sm[i] = 0;
			REP(j, 0, i) {
				if (s.substr(0, j) != s.substr(0, i).substr(i - j)) continue;
				sm[i] += (j < n ? j : n - 1);
				if (j < n && s[j] - '0' == x) nx[i][x].v = j + 1;
				else if (j == n) nx[i][x].p += n - 1;
				else nx[i][x].p += j, nx[i][x].q ++;
			}
		}
		mems(f, 0), f[0][0][0][0] = 1;
		REP(i, 1, k / max(n - 1, 1) + n * 4) {
			REP(x, 0, n) REP(y, 0, 80) REP(z, 0, 1) {
				if (!f[x][y][z].any()) continue;
				auto [p, q, r] = nx[x][0];
				if (y + r <= 80) g[p][y + r][z | (p == n)] |= f[x][y][z] << (q + y + r);
				p = nx[x][1].v, q = nx[x][1].p, r = nx[x][1].q;
				g[p][y][z | (p == n)] |= f[x][y][z] << (q + y);
			}
			REP(x, 0, n) REP(y, 0, 80) REP(z, 0, 1) {
				f[x][y][z] = g[x][y][z], g[x][y][z] = 0;
				if (sm[x] <= k && z && f[x][y][z][k - sm[x]]) m = i, tp = x, tq = z, tr = k - sm[x];
			}
			if (m > 0) break;
		}
		if (!m) { cout << "Impossible\n"; return 0; }
		mems(h, 0), h[0][0][0][0] = 1;
		REP(i, 0, m) REP(x, 0, n) REP(y, 0, 1) {
			if (!h[i][x][y].any()) continue;
			auto [p, q, r] = nx[x][0];
			h[i + 1][p][y | (p == n)] |= h[i][x][y] << (q + r * (m - i));
			p = nx[x][1].v, q = nx[x][1].p, r = nx[x][1].q;
			h[i + 1][p][y | (p == n)] |= h[i][x][y] << q;
		}
		DEP(i, m, 1) {
			int ck = 0;
			REP(x, 0, n) REP(y, 0, 1) {
				if (ck) break;
				auto [p, q, r] = nx[x][0];
				if (p == tp && (y | (p == n)) == tq) {
					int w = q + r * (m - i + 1);
					if (tr >= w && h[i - 1][x][y][tr - w]) { b[i] = 0, ck = 1, tp = x, tq = y, tr -= w; break; }
				}
				p = nx[x][1].v, q = nx[x][1].p, r = nx[x][1].q;
				if (p == tp && (y | (p == n)) == tq) {
					int w = q;
					if (tr >= w && h[i - 1][x][y][tr - w]) { b[i] = 1, ck = 1, tp = x, tq = y, tr -= w; break; }
				}
			}
		}
		REP(i, 1, m) cout << b[i];
		cout << '\n';
		return 0;
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(0);
	int O, T = 1; cin >> O >> T;
	while (T --) Milkcat::main();
	return 0;
}