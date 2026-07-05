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
	const int N = 255;
	int n, m, rs, a[N], b[N], f[N][N][N];
	int cr(int x, int y) {
		if (x <= 0) x += y;
		if (x > y) x -= y;
		return x;
	}
	int main() {
		cin >> n >> m;
		REP(i, 1, n) cin >> a[i];
		REP(i, 1, m) cin >> b[i];
		if (m == 1) {
			REP(i, 1, n) b[1] ^= a[i];
			if (b[1]) cout << "No\n";
			else {
				cout << "Yes\n";
				REP(i, 1, n - m) cout << "1 ";
				cout << '\n';
			}
			return 0;
		}
		f[1][1][1] = 1, rs = 0;
		REP(i, 1, n) REP(j, 1, n) REP(k, 1, i + j) {
			int x = i + j - 1;
			if (k > 1 && k <= i) f[i][j][k] |= f[i - 1][j][cr(k - 2, x)];
			if (k > i + 1) f[i][j][k] |= f[i][j - 1][cr(k - 2, x)];
			if (k < i - 1) f[i][j][k] |= f[i - 1][j][cr(k + 1, x)];
			if (k < i + j && k > i) f[i][j][k] |= f[i][j - 1][cr(k + 1, x)];
		}
		REP(i, 1, n) {
			int w = 0, t = 0;
			REP(j, i, n) {
				w ^= a[j], t ++;
				if (w == b[1]) rs |= f[t][n - t][cr(n - j, n)];
				if (w == b[2]) rs |= f[n - t][t][cr(n - i + 1, n)];
			}
		}
		if (!rs) cout << "No\n";
		else {
			cout << "Yes\n";
			REP(i, 1, n - m) cout << "1 ";
			cout << '\n';
		}
		return 0;
	}
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(0);
	int O, T = 1; cin >> O >> T;
	while (T --) Milkcat::main();
	return 0;
}