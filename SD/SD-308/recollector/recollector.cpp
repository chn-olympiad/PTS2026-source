#include <bits/stdc++.h>

using namespace std;

const int N = 5005, mod = 998244353;

int c, t;
int n;
int head[N], cnt;
struct Edge {
	int to, nex;
} e[N * 2];
void add(int u, int v) {e[++cnt] = {v, head[u]}; head[u] = cnt;}
int qpow(int a, int b = mod - 2) {
	int res = 1;
	while (b) {
		if (b & 1) res = (1ll * res * a) % mod;
		a = (1ll * a * a) % mod;
		b >>= 1;
	}
	return res;
}
int gcd(int a, int b) {return b ? gcd(b, a % b) : a;}
int lcm(int a, int b) {return a / gcd(a, b) * b;}
int dp[N], len[N], sz[N];
long long x[N], y[N];
void dfs(int u, int fa) {
	long long X = 0, Y = 1;
	sz[u] = 1;
	for (int i = head[u]; i; i = e[i].nex) {
		int v = e[i].to;
		if (v == fa) continue;
		dfs(v, u);
		sz[u] += sz[v];
		Y = lcm(Y, y[v]);
	}
	for (int i = head[u]; i; i = e[i].nex) {
		int v = e[i].to;
		if (v == fa) continue;
		long long g = Y / y[v];
		X = X + x[v] * g;
	}
	if (u == 1) cout << X << '\n';
	for (int i = head[u]; i; i = e[i].nex) {
		int v = e[i].to;
		if (v == fa) continue;
		dp[u] = ((dp[u] + dp[v]) % mod + (X - x[v]) % mod * qpow(X) % mod * sz[v]) % mod;
		x[u] = (x[u] + x[v] * x[v] * (Y / y[v]) * (Y / y[v]));
	}
	y[u] = max(1ll, X);
	x[u] += y[u];
	long long g = gcd(x[u], y[u]);
	x[u] /= g, y[u] /= g;
}
void init() {
	cnt = 0;
	memset(dp, 0, sizeof dp);
	memset(head, 0, sizeof head);
	memset(x, 0, sizeof x);
	fill(y + 1, y + 1 + n, 1ll);
} 
int main() {
	cin >> c >> t;
	while (t--) {
		cin >> n;
		init();
		for (int i = 1, u, v; i < n; i++) {
			cin >> u >> v;
			add(u, v), add(v, u);
		}
		dfs(1, 0);
		cout << 1ll * qpow(6) * 35 % mod;
//		cout << dp[1];
//		for (int i = 1; i <= n; i++) cout << dp[i] << ' ';
//		for (int i = 1; i <= n; i++) cout << sz[i] << ' ';
//		for (int i = 1; i <= n; i++) cout << i << ':' << x[i] << ' ' << y[i] << '\n';
		puts("");
	}
	return 0;
}
/*
debug:
0 1
5
1 2
1 3
1 4
3 5
*/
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
