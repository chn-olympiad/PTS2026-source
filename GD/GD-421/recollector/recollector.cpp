#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;
using ldb = long double;

const int N = 5005, mod = 998244353;
int c, t, n;
ll p, sum, inv[N * N];
vector<int> e[N];
bool vis[N];

ll qpow(ll x, int k) {
	x %= mod;
	ll res = 1;
	while (k) {
		if (k & 1) res = res * x % mod;
		x = x * x % mod, k >>= 1;
	}
	return res;
}

int calc(int u, int fa, int d) {
	int cnt = 0;
	ll sum = 0, l = 1;
	(::sum += d) %= mod;
	if (u != 1 && e[u].size() == 1) return 1;
//	cerr << u << ' ' << d << '\n';
	for (int v : e[u]) {
		if (v == fa) continue;
		cnt += vis[v];
		int k = calc(v, u, d + !vis[v]);
		if (vis[v]) l = k;
		sum += k;
	}
//	cerr << p << ' ' << l << ' ' << sum << ' ' << inv[sum] << '\n';
	p = p * l % mod * inv[sum] % mod;
	if (cnt > 1 || cnt == 0) p = 0;
	return l + 1;
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> c >> t;
	for (int i = 0; i < N; ++i)
		inv[i] = qpow(i, mod - 2);
	while (t--) {
		cin >> n;
		for (int i = 1; i <= n; ++i) e[i].clear();
		for (int i = 1, u, v; i < n; ++i) {
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if (n <= 20) {
			if (n == 1) {
				cout << "0\n";
				continue;
			}
			ll res = 0;
			for (int i = 0; i < (1 << (n - 1)); ++i) {
//				int i = 1 + 4;
				for (int j = 2; j <= n; ++j)
					vis[j] = ((i >> (j - 2)) & 1);
				p = 1, sum = 0;
				calc(1, 0, 0);
//				cerr << p << ' ' << sum << '\n';
				(res += p * sum) %= mod;
			}
			cout << res << '\n';
		} else cout << "0\n";
	}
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
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
