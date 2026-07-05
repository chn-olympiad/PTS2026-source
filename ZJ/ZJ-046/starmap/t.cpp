#include <bits/stdc++.h>
#define REP(i, l, r) for (int i = (l); i <= (r); i ++)
#define DEP(i, r, l) for (int i = (r); i >= (l); i --)
#define CUP(i, l, r) for (int i = (l); i < (r); i ++)
#define fi first
#define se second
#define pb emplace_back
#define mems(a, v) memset((a), (v), sizeof(a))
#define memc(a, b) memset((a), (b), sizeof(b))
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) (int)((x).size())
using namespace std;

int main() {
	int o, t; cin >> o >> t;
	while (t --) {
		int n, m, k, p, x, y;
		cin >> n >> m >> k >> p;
		vector<int> d(n + 1);
		REP(i, 1, m) cin >> x >> y, d[x] ^= 1, d[y] ^= 1;
		int s = n * (n - 1) / 2, t = k * (k - 1) / 2;
		if (k & 1) {	
			int ct = 0;
			REP(i, 1, n) d[i] ^= ((n - 1) & 1), ct += d[i];
			int w = s - ct / 2;
			if (!(t & 1) && ((s ^ m ^ ct / 2) & 1)) w -= (ct ? 1 : 3);
			cout << w << " 1\n";
		} else {
			cout << s - (!(t & 1) && ((s ^ m) & 1)) << " 1\n";
		}
	}
	return 0;
}