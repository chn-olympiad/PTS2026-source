#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll MOD = 998244353;
const int MAXN = 5e3 + 5;
int C, T, n, son[MAXN];
vector<int> g[MAXN];
vector<ll> p[MAXN];
ll ans;

ll fac[MAXN], inv[MAXN];
ll qpow(ll x, ll y) {
	ll res = 1;
	for ( ; y; y /= 2, x = x * x % MOD)
		if (y & 1)
			res = res * x % MOD;
	return res;
}

void init() {
	ans = 0;
	for (int i = 1; i <= n; i++) g[i].clear();
	for (int i = 1; i <= n; i++) p[i].clear();
	for (int i = 1; i <= n; i++) son[n] = 0;
}

void dfs(int x, int f) {
	int mx_p = 0;
	son[x] = 1;
	for (int y : g[x]) {
		if (y == f) continue;
		dfs(y, x);
		mx_p = max(mx_p, (int)p[y].size() - 1);
		son[x] += son[y];
	}
	
	
	p[x].resize(mx_p + 2);
	if (mx_p == 0) {
		p[x][1] = 1;
		return;
	}
	
	vector<ll> d;
	d.push_back(1);
	for (int y : g[x]) {
		if (y == f) continue;
		for (int i = 1; i < p[y].size(); i++) {
			d.push_back(0);
		}
		for (int i = d.size() - 1; i >= 0; i--) {
			d[i] = 0;
			for (int j = min((int)p[y].size() - 1, i); j >= 1 && i - j <= d.size() - p[y].size() + 1; j--) {
				d[i] = (d[i] + d[i - j] * p[y][j] % MOD) % MOD;
			}
		}
	}
	
	for (int y : g[x]) {
		if (y == f) continue;
		vector<ll> d0;
		vector<ll> d_ = d;
		d0.resize(d.size() - p[y].size() + 1);
		ll q = qpow(p[y][p[y].size() - 1] , MOD - 2);
		for (int i = d0.size() - 1; i >= 0; i--) {
			d0[i] = d_[i + p[y].size() - 1] * q % MOD;
			for (int j = 1; j < p[y].size(); j++) {
				d_[i + j] = (d_[i + j] - d0[i] * p[y][j] % MOD + MOD) % MOD;
			}
		}
		ll cnt = 0;
		for (int i = 0; i < d0.size(); i++) {
			for (int j = 1; j < p[y].size() && i + j <= 5000; j++) {
				ll tmp = p[y][j] * inv[i + j] % MOD * j % MOD * d0[i] % MOD;
				p[x][j + 1] = (p[x][j + 1] + tmp) % MOD;
				cnt = (cnt + tmp) % MOD;
			}
		}
		ans = (ans + (1 - cnt + MOD) % MOD * son[y] % MOD) % MOD;
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	fac[0] = 1;
	for (int i = 1; i <= 5000; i++) fac[i] = fac[i - 1] * i % MOD;
	inv[5000] = qpow(fac[5000], MOD - 2);
	for (int i = 4999; i >= 0; i--) inv[i] = inv[i + 1] * (i + 1) % MOD;
	for (int i = 1; i <= 5000; i++) inv[i] = inv[i] * fac[i - 1] % MOD;
	
	scanf("%d%d", &C, &T);
	while (T--) {
		scanf("%d", &n);
		init();
		for (int i = 1; i < n; i++) {
			int u, v; scanf("%d%d", &u, &v);
			g[u].push_back(v), g[v].push_back(u);
		}
		dfs(1, 0);
		printf("%lld\n", ans);
	}
	return 0;
}

