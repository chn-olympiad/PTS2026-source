#include <bits/stdc++.h>

using namespace std;

template<typename T>
void read(T& x) {
	x = 0;
	bool f = false;
	char ch = getchar();
	while (!isdigit(ch)) {
		if (ch == '-') f = true;
		ch = getchar();
	}
	while (isdigit(ch)) {
		x = (x << 3) + (x << 1) + (ch ^ 0x30);
		ch = getchar();
	}
	if (f) x = -x;
} 
template<typename T>
void print(const T& x) {
	if (x > 9) print(x / 10);
	putchar((x % 10) ^ 0x30);
}
template<typename T>
void println(T x) {
	if (x < 0) {
		putchar('-');
		x = -x;
	}
	print(x); putchar('\n');
}
template<typename T>
void printcs(T x) {
	if (x < 0) {
		putchar('-');
		x = -x;
	}
	print(x); putchar(' ');
}
constexpr int mod = 998244353, N = 5e3 + 10;
using ll = long long;
int fp(ll x, int n) {
	ll r = 1;
	while (n) {
		if (n & 1) (r *= x) %= mod;
		(x *= x) %= mod;
		n >>= 1;
	}
	return r;
}
int inv[N];
void solve() {
	int n; read(n);
	vector<vector<int>> G(n + 10);
	for (int i = 1; i < n; i++) {
		static int x, y;
		read(x), read(y);
		G[x].push_back(y);
		G[y].push_back(x);
	}
	vector<int> mxd(n + 10), sz(n + 10);
	vector<vector<int>> dp(n + 5, vector<int>(n + 5));
	function<void(int, int)> dfspre = [&](int u, int fa) {
		mxd[u] = sz[u] = 1;
		for (int v : G[u]) {
			if (v == fa) continue;
			dfspre(v, u);
			mxd[u] = max(mxd[v] + 1, mxd[u]);
			sz[u] += sz[v];
		}
	};
	
	dfspre(1, 1);
//	for (int i = 1; i <= n; i++) cout << i << ' ' << mxd[i] << ' ' << sz[i] << endl;
	int ans = 0;
	function<void(int, int)> dfs = [&](int u, int fa) {
//		cout << u << endl;
		if (G[u].size() == 1 && G[u].front() == fa) {
			dp[u][1] = 1;
			return;
		}
		vector<vector<int>> f(G[u].size() + 2, vector<int>(sz[u] + 3));
		vector<int> g(sz[u] + 3), nxt;
		vector<int> szu(G[u].size() + 2);
		int idx = 0;
		g[0] = f[0][0] = 1;
//		cout << u << endl;
		for (const int v : G[u]) {
			if (v == fa) continue;
			dfs(v, u);
			for (int i = 0; i <= szu[idx]; i++) {
				for (int j = 1; j <= mxd[v]; j++) {
					(f[idx + 1][i + j] += (ll) f[idx][i] * dp[v][j] % mod) %= mod;
				}
			}
			szu[idx + 1] = szu[idx] + sz[v];
			++idx;
		}
		int szsuf = 0;
		vector<int> tmp;
		for (int _ = (int) G[u].size() - 1; _ >= 0; _--) {
			const int v = G[u][_];
			if (v == fa) continue;
			idx--;
			int sump = 0;
			tmp = vector<int>(sz[u] + 3);
			for (int i = 0; i <= szu[idx]; i++) {
				for (int j = 0; j <= szsuf; j++) {
					(tmp[i + j] += (ll) f[idx][i] * g[j] % mod) %= mod;
				}
			}
			for (int i = 0; i <= mxd[v]; i++) {
				for (int j = 0; j <= szu[idx] + szsuf; j++) {
					int p = (ll) dp[v][i] * tmp[j] % mod * i % mod * inv[i + j] % mod;
					(sump += p) %= mod;
					(dp[u][i + 1] += p) %= mod;
				}
			}
			sump = (1 + mod - sump) % mod;
			(ans += (ll) sz[v] * sump % mod) %= mod;
			///////////////
			nxt = vector<int>(sz[u] + 3, 0);
			for (int i = 0; i <= szsuf; i++) {
				for (int j = 1; j <= mxd[v]; j++) {
					(nxt[i + j] += (ll) g[i] * dp[v][j] % mod) %= mod;
				}
			}
			swap(nxt, g);
			szsuf += sz[v];
		}
	};
	dfs(1, 1);
	println(ans);
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	for (int i = 1; i < N; i++) inv[i] = fp(i, mod - 2);
	int c, t;
	read(c), read(t);
	while (t--) {
		solve();
	}
	return 0;
} 
