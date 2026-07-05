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
	const int N = 505, M = 55;
	struct { int v, p, q; } nx[N][2];
	int n, k, ck, sm[N], f[N][M][N][2]; string s;
	int main() {
		cin >> n >> k >> s, ck = 0;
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
		REP(t, 1, n + k) {
			mems(f, 0), f[0][0][0][0] = 1;
			REP(i, 0, t) REP(x, 0, n) REP(j, 0, k) REP(y, 0, 1) {
				if (!f[i][x][j][y]) continue;
				{
					auto [p, q, r] = nx[x][0];
					int w = j + q + r * (t - i);
					if (w <= k) f[i + 1][p][w][y | (p == n)] = 1;
				}
				{
					auto [p, q, r] = nx[x][1];
					int w = j + q;
					if (w <= k) f[i + 1][p][w][y | (p == n)] = 1;
				}
			}
			REP(x, 0, n) {
				if (sm[x] > k || !f[t][x][k - sm[x]][1]) continue;
				cout << t << '\n', ck = 1; break;
			}
			if (ck) break;
		}
		if (!ck) cout << "Impossible\n";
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