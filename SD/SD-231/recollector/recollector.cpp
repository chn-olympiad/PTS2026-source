#include <bits/stdc++.h>

using namespace std;

using ll = long long;

namespace PTqwq {
	
int readqwq() {
	int x = 0;
	bool f = false;
	char c = getchar();
	for (; c < '0' || c > '9'; c = getchar()) f |= (c == '-');
	for (; c >= '0' && c <= '9'; c = getchar()) x = (x << 1) + (x << 3) + (c - '0');
	if (f) {
		x = -x;
	}
	return x;
}

ll readllqwq() {
	ll x = 0;
	bool f = false;
	char c = getchar();
	for (; c < '0' || c > '9'; c = getchar()) f |= (c == '-');
	for (; c >= '0' && c <= '9'; c = getchar()) x = (x << 1) + (x << 3) + (c - '0');
	if (f) {
		x = -x;
	}
	return x;
}

const ll mod = 998244353;

ll powerQ(ll a, ll b) {
	ll x = 1;
	for (; b > 0; b /= 2, a = a * a % mod) {
		if (b % 2 == 1) {
			x = x * a % mod;
		}
	}
	return x;
}

int n, siz[5050], ord[5050], siz1[5050], cntS;
vector<int> g[5050];
ll curInv[5050], dp[5050][5050], dp1[5050][5050], dp2[5050], ans, siz2[5050];

void update(int x, int u) {
	for (int i = 0; i <= siz1[x]; ++ i) dp2[i] = dp1[x][i];
	for (int i = 0; i <= siz1[x] + siz[u]; ++ i) dp1[x][i] = 0;
	for (int i = 0; i <= siz1[x]; ++ i) {
		for (int j = 0; j <= siz[u]; ++ j) {
			dp1[x][i + j] = (dp1[x][i + j] + dp2[i] * dp[u][j]) % mod;
		}
	}
	siz1[x] += siz[u];
}

void slvQry(int u, int l, int r, int dep) {
	if (l == r) {
		for (int i = 0; i <= siz1[dep]; ++ i) {
			for (ll j = 0; j <= siz[ord[l]]; ++ j) {
				ll curp = dp1[dep][i] * dp[ord[l]][j] % mod;
				curp = curp * curInv[i + j] % mod * j % mod;
				dp[u][j + 1] = (dp[u][j + 1] + curp) % mod;
				ll cursz = siz2[ord[l]];
				cursz = curp % mod * cursz % mod;
				ans = (ans + cursz) % mod;
			}
		}
		return;
	}
	int mid = (l + r) / 2;
	siz1[dep + 1] = siz1[dep];
	for (int i = 0; i <= siz1[dep]; ++ i) {
		dp1[dep + 1][i] = dp1[dep][i];
	}
	for (int i = l; i <= mid; ++ i) {
		update(dep + 1, ord[i]);
	}
	slvQry(u, mid + 1, r, dep + 1);
	siz1[dep + 1] = siz1[dep];
	for (int i = 0; i <= siz1[dep]; ++ i) {
		dp1[dep + 1][i] = dp1[dep][i];
	}
	for (int i = mid + 1; i <= r; ++ i) {
		update(dep + 1, ord[i]);
	}
	slvQry(u, l, mid, dep + 1);
}

void dfs(int u, int fa) {
	siz[u] = 1;
	siz2[u] = 1;
	int cntL = 0;
	for (auto v : g[u]) {
		if (v != fa) {
			cntL ++;
			dfs(v, u);
			siz[u] = max(siz[u], siz[v] + 1);
			siz2[u] += siz2[v];	
		}
	}
	
	if (cntL == 0) {
		dp[u][1] = 1;
		return;
	}
	
	cntS = 0;
	for (auto v : g[u]) {
		if (v != fa) {
			ord[++ cntS] = v;
		}
	}
	siz1[0] = 0;
	for (int i = 0; i <= siz1[0]; ++ i) dp1[0][i] = 0;
	dp1[0][0] = 1;
	slvQry(u, 1, cntS, 0);
}

void solveQ() {
	n = readqwq();
	for (int i = 1; i <= n; ++ i) {
		g[i].clear();
	}

	for (int i = 1; i < n; ++ i) {
		int u = readqwq();
		int v = readqwq();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	
	for (int i = 0; i <= n + 1; ++ i) {
		siz[i] = 0;
		siz1[i] = 0;
		siz2[i] = 0;
		curInv[i] = powerQ(i, mod - 2) % mod;
		for (int j = 0; j <= n + 1; ++ j) {
			dp[i][j] = 0;
		}
	}
	
	ans = 0;
	
	dfs(1, 0);
	ans = (mod - ans % mod) % mod;
	for (int i = 2; i <= n; ++ i) {
		ans = (ans + 1ll * siz2[i] % mod) % mod;
	}
	
	ans = (ans % mod + mod) % mod;
	ans %= mod;
	printf("%lld\n", ans);
}

void Solve() {
	int curC = readqwq();
	int T = readqwq();
	for (int i = 1; i <= T; ++ i) {
		solveQ();
	}
}
	
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	PTqwq::Solve();
	
	return 0;
}
