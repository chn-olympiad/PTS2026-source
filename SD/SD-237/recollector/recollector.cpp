#include <bits/stdc++.h>
#define SZ(x) (int)(x).size()
#define ALL(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;

const int MAXN = 5005, MOD = 998244353;
int c, t;
int n, s;
vector<pair<int, int>> e[MAXN];
int p;
int f[MAXN], inv[MAXN];
int sumc, ans;

bool check(int u, int fa) {
	if (fa && SZ(e[u]) == 1) return true;
	bool has = false;
	for (auto it : e[u]) {
		int v = it.first, id = it.second;
		if (v != fa) {
			if ((s >> id) & 1) {
				if (has) return false;
				has = true;
			}
		}
	}
	if (!has) return false;
	for (auto it : e[u]) {
		int v = it.first;
		if (v != fa) {
			if (!check(v, u)) return false;
		}
	}
	return true;
}

void dfs1(int u, int fa) {
	if (fa && SZ(e[u]) == 1) {
		f[u] = 1;
		return;
	}
	int x = 0, sum = 0;
	for (auto it : e[u]) {
		int v = it.first, id = it.second;
		if (v != fa) {
			dfs1(v, u);
			if ((s >> id) & 1) x = v;
			sum += f[v];
		}
	}
	p = (ll)p * f[x] % MOD * inv[sum] % MOD;
	f[u] = f[x] + 1;
}

void dfs2(int u, int fa, int cnt) {
	sumc += cnt;
	if (sumc >= MOD) sumc -= MOD;
	for (auto it : e[u]) {
		int v = it.first, id = it.second;
		if (v != fa) {
			if ((s >> id) & 1) dfs2(v, u, cnt);
			else dfs2(v, u, cnt + 1);
		}
	}
}

void solve() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		e[i].clear();
	}
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back({v, i - 1});
		e[v].push_back({u, i - 1});
	}
	if (c <= 5) {
		ans = 0;
		for (s = 0; s < (1 << (n - 1)); s++) {
			if (!check(1, 0)) continue;
			p = 1;
			dfs1(1, 0);
			sumc = 0;
			dfs2(1, 0, 0);
			ans = (ans + (ll)p * sumc) % MOD;
		}
		cout << ans << "\n";
	}
	else {
		cout << "0\n";
	}
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> c >> t;
	inv[1] = 1;
	for (int i = 2; i < MAXN; i++) {
		inv[i] = ((ll)MOD - MOD / i) * inv[MOD % i] % MOD;
	}
	while (t--) solve();
}
