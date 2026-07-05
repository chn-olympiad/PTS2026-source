#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int P = 998244353;
void add(int &p, int v) { p += v; if (p >= P) p -= P; } 
void dec(int &p, int v) { p -= v; if (p < 0) p += P; }
ll fpow(ll a, ll b) {
	if (b == 0) return 1;
	ll tmp = fpow(a, b / 2);
	if (b % 2 == 0) return tmp * tmp % P;
	return tmp * tmp % P * a % P;
}
ll inv[10000];
void solve() {
	int n; cin >> n;
	vector<vector<int>> g(n + 10);
	for (int i = 1; i < n; i++) {
		int x, y; cin >> x >> y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	vector<vector<int>> dp(n + 10, vector<int>(n + 10));
	vector<int> dep(n + 10), sz(n + 10), res(n + 10), F(n + 10), cnt(n + 10);
	function<void(int, int)> dfs = [&](int p, int fa) {
		F[p] = fa;
		vector<int> vec;
		for (int ed : g[p]) {
			if (ed == fa) continue; 
			vec.push_back(ed);
			dfs(ed, p);
			dep[p] = max(dep[p], dep[ed] + 1);
			sz[p] += sz[ed];
		}
		vector<unordered_map<int, int>> pre(vec.size() + 5), suf(vec.size() + 5);
		pre[0][0] = 1, suf[vec.size() + 1][0] = 1;
		for (int i = 1; i <= (int) vec.size(); i++) {
			int ed = vec[i - 1];
			for (int j = 0; j <= dep[ed]; j++) {
				if (dp[ed][j] == 0) continue;
				for (auto it : pre[i - 1])
					pre[i][it.first + j] = (pre[i][it.first + j] + 1ll * it.second * dp[ed][j]) % P;
			}
		}
		for (int i = vec.size(); i >= 1; i--) {
			int ed = vec[i - 1];
			for (int j = 0; j <= dep[ed]; j++) {
				if (dp[ed][j] == 0) continue;
				for (auto pr : suf[i + 1])
					suf[i][pr.first + j] = (suf[i][pr.first + j] + 1ll * pr.second * dp[ed][j]) % P;
			}
		}
		for (int i = 1; i <= (int) vec.size(); i++) {
			int ed = vec[i - 1];
			unordered_map<int, int> f;
			for (auto pr1 : pre[i - 1])
				for (auto pr2 : suf[i + 1])
					f[pr1.first + pr2.first] = (f[pr1.first + pr2.first] + 1ll * pr1.second * pr2.second) % P;
			for (int j = 0; j <= dep[ed]; j++) {
				if (dp[ed][j] == 0) continue;
				for (auto pr : f) {
					int vl = 1ll * pr.second * dp[ed][j] % P * inv[j + pr.first] % P * j % P;
					add(res[ed], vl), add(dp[p][j + 1], vl);
				}
			}
		}
		if ((int) vec.size() == 0) dp[p][1] = dep[p] = 1;
	};
	dfs(1, 0);
	for (int i = 1; i <= n; i++) {
		int p = i;
		while (p != 0) cnt[p]++, p = F[p];
	}
	int ans = 0;
	for (int i = 2; i <= n; i++)
		add(ans, 1ll * cnt[i] * (1 - res[i] + P) % P);
	cout << ans << '\n';
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	for (int i = 1; i < 10000; i++)
		inv[i] = fpow(i, P - 2);
	int c, T; cin >> c >> T;
	while (T--) solve();
	return 0;
}
