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
namespace Milkcat {
	typedef long long LL;
	typedef pair<int, int> pii;
	const int N = 1e6 + 5;
	int n, q, x, y, z, o1, o2, d[N], r[N], fa[N], de[N];
	vector<int> G[N], E[N], b[N];
	void dfs(int x, int fa) {
		d[x] = 0, E[x].clear();
		for (int y : G[x]) {
			if (y == fa) continue;
			dfs(y, x), d[x] = max(d[x], d[y] + 1), E[x].pb(y);
		}
		if (d[x] > 0) b[d[x]].pb(x);
	}
	void star() {
		int r = 0;
		REP(i, 1, n)
			if (SZ(G[i]) == n - 1) r = i;
		REP(te, 1, q) {
			cin >> x >> y >> o1 >> o2 >> z;
			set<int> s{x}, t{y}; int w = 0;
			if (o1 && x != y) s = {r, x, y};
			if (o2 && x != y) t = {r, x, y};
			for (int x : s) for (int y : t) {
				int p = 0;
				if (x == y) p = 1;
				else if (x == r) p = 2;
				else if (y == r) p = 2;
				else p = 3;
				w += (p <= z);
			}
			cout << w << '\n';
		}
	}
	void dfs2(int x) {
		for (int y : G[x])
			if (y != fa[x]) de[y] = de[x] + 1, fa[y] = x, dfs2(y);
	}
	void re1() {
		dfs2(1);
		REP(te, 1, q) {
			cin >> x >> y >> o1 >> o2 >> z;
			if (!o1 && !o2) cout << (x == y) << '\n';
			else if (!o1 || !o2) cout << "1\n";
			else {
				int w = de[x] + de[y];
				for (; x != y; x = fa[x])
					if (de[x] < de[y]) swap(x, y);
				w -= de[x] * 2 - 1;
				cout << w << '\n';
			}
		}
	}
	int main(int O) {
		cin >> n;
		REP(i, 2, n) cin >> x >> y, G[x].pb(y), G[y].pb(x);
		cin >> q;
		if (O == 1) { star(); return 0; }
		if (O == 2) { re1(); return 0; }
		REP(te, 1, q) {
			int ct = 0, rs = 1;
			cin >> x >> y >> o1 >> o2 >> z, dfs(x, 0);
			REP(i, 1, n) r[i] = 0;
			REP(i, 1, d[x]) {
				for (int x : b[i])
					sort(ALL(E[x]), [&](int x, int y) { return r[x] > r[y]; });
				auto cmp = [&](int x, int y) {
					int A = SZ(E[x]), B = SZ(E[y]);
					CUP(i, 0, min(A, B))
						if (r[E[x][i]] != r[E[y][i]]) return r[E[x][i]] < r[E[y][i]];
					return (A < B);
				};
				stable_sort(ALL(b[i]), cmp), r[b[i][0]] = ++ ct;
				CUP(j, 1, SZ(b[i])) {
					int x = b[i][j], y = b[i][j - 1];
					ct += cmp(y, x), r[x] = ct;
				}
				b[i].clear();
			}
			REP(i, 1, n) rs += (r[i] > r[y]);
			cout << (rs <= z) << '\n';
		}
		return 0;
	}
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(0);
	int O, T = 1; cin >> O;
	while (T --) Milkcat::main(O);
	return 0;
}