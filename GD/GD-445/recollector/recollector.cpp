#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5005, mod = 998244353;
int qpow(int x, int y) { int a = 1; for (; y; y >>= 1, (x *= x) %= mod) if (y & 1) (a *= x) %= mod; return a; }
inline void inc(int &x, int y) { x += y; if (x > mod) x -= mod; }
int n, ans, inv[N], siz[N], f[N][N], g[N], tmp[N]; vector <int> G[N];
void dfs(int u, int fa) {
	if (G[u].size() == 1) f[u][1] = 1; siz[u] = 1; vector <int> vec;
	for (int v : G[u]) if (v != fa) dfs(v, u), siz[u] += siz[v], vec.push_back(v);
	int t = vec.size(); 
	vector <vector <int>> pre(t + 5), suf(t + 5); vector <int> ps(t + 5), ss(t + 5);
	for (int o = 0; o < t + 5; o++) pre[o].resize(siz[u] + 1), suf[o].resize(siz[u] + 1);
	for (int sz = 0, i = 1; i <= t; i++) ps[i] = sz += siz[vec[i - 1]];
	for (int sz = 0, i = t; i >= 1; i--) ss[i] = sz += siz[vec[i - 1]];
	pre[0][0] = 1; int sz = 0;
	for (int o = 1; o <= t; o++) {
		int t = vec[o - 1]; memset(tmp, 0, sizeof tmp);
		for (int i = 0; i <= sz; i++) {
			for (int j = 1; j <= siz[t]; j++) inc(tmp[i + j], pre[o - 1][i] * f[t][j] % mod);
		} sz += siz[t]; for (int i = 0; i <= sz; i++) pre[o][i] = tmp[i];
	}
	suf[t + 1][0] = 1; sz = 0;
	for (int o = t; o >= 1; o--) {
		int t = vec[o - 1]; memset(tmp, 0, sizeof tmp);
		for (int i = 0; i <= sz; i++) {
			for (int j = 1; j <= siz[t]; j++) inc(tmp[i + j], suf[o + 1][i] * f[t][j] % mod);
		} sz += siz[t]; for (int i = 0; i <= sz; i++) suf[o][i] = tmp[i];
	}
	for (int o = 1; o <= t; o++) {
		int v = vec[o - 1];
		memset(tmp, 0, sizeof tmp);
		for (int i = 0; i <= ps[o - 1]; i++) {
			for (int j = 0; j <= ss[o + 1]; j++) inc(tmp[i + j], pre[o - 1][i] * suf[o + 1][j] % mod);
		} for (int i = 0; i <= siz[u]; i++) g[i] = tmp[i];
		int sum = 0;
		for (int i = 1; i <= siz[v]; i++) for (int j = 0; j <= siz[u] - siz[v]; j++) {
			int p = f[v][i] * i % mod * g[j] % mod * inv[i + j] % mod;
			inc(sum, p); inc(f[u][i + 1], p);
		} inc(ans, (1 + mod - sum) * siz[v] % mod);
	}
}

signed main() {
	freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout);
//	freopen("recollector7.in", "r", stdin);
	ios::sync_with_stdio(false); cin.tie(nullptr);
	for (int i = 1; i < N; i++) inv[i] = qpow(i, mod - 2);
	int _, T; for (cin >> _ >> T; T--; ) {
		cin >> n; ans = 0;
		for (int i = 1; i <= n; i++) G[i].shrink_to_fit(), G[i].clear(), fill(f[i] + 1, f[i] + n + 1, 0);
		for (int i = 1, x, y; i < n; i++) {
			cin >> x >> y;
			G[x].push_back(y); G[y].push_back(x);
		} dfs(1, 0); cout << ans << '\n';
	}
	return 0;
}
