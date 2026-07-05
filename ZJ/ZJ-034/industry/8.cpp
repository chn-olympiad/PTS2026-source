#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector < int >;
using pii = pair < int, int >;
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define qio() cin.tie(0) -> sync_with_stdio(0)
#define L(i, l, r) for (int i = l; i <= (int)(r); i++)
#define R(i, r, l) for (int i = r; i >= (int)(l); i--)

void FileIO() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
}

int testid;
const int N = 1e5 + 5;

int n, m;
vi G[N];

namespace test56 {
	string str[N];
	void dfs(int u, int f) {
		int sons = 0;
		vector < string > pool;
		for (auto v : G[u]) if (v != f) {
			dfs(v, u);
			sons++;
			pool.pb(str[v]);
		}
		sort(all(pool), greater < string >());
		str[u] = "1";
		for (auto x : pool) str[u] += x;
		str[u] += '0';
	}
	int solve(int s, int t, int r) {
		dfs(s, 0);
		int rnk = 1;
		L(i, 1, n) rnk += str[i] > str[t];
		return rnk <= r;
	}
}

int main() {
	qio(), cin >> testid >> n;
	L(i, 1, n - 1) {
		int u, v;
		cin >> u >> v;
		G[u].pb(v);
		G[v].pb(u);
	}
	cin >> m;
	for (int s, t, o0, o1, r; m--; ) {
		cin >> s >> t >> o0 >> o1 >> r;
//		if (testid <= 6 && testid >= 5) {
			cout << test56::solve(s, t, r) << '\n';
			continue;
//		}
	}
	return 0;
}
