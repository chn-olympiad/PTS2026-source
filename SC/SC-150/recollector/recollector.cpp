#include<bits/stdc++.h>
using namespace std;

#define x first
#define y second
#define pb push_back
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define ll long long
#define vec vector

const int MAXN = 5e2 + 5, mod = 998244353;
int n, inv[MAXN], fa[MAXN];
vec<int> G[MAXN];

int ksm(ll a, int b) {
	int c = 1;
	for (; b; b >>= 1, a = 1LL * a * a % mod) if (b & 1) c = 1LL * c * a % mod;
	return c;	
}

void init(int N) {
	for (int i = 1; i <= N; ++i) inv[i] = ksm(i, mod - 2);
}

void getfa(int u, int f) {
	fa[u] = f;
	for (auto v : G[u]) {
		if (v != f) {
			getfa(v, u);
		}
	}	
}

namespace Sub1 {
	int f[MAXN], son[MAXN], l[MAXN], suml[MAXN], P[MAXN];
	
	void getl(int u) {
		l[u] = P[u], suml[u] = 0;
		for (auto v : G[u]) {
			if (v != fa[u])
				getl(v), suml[u] += l[v], P[u] *= P[v];
		}
		l[u] = l[son[u]] + 1;
	}
	void dfs2(int u, int cnt, int p) { // 轻边个数 
		if (son[u] == 0) return ;
		int np = 1LL * p * l[son[u]] % mod * inv[suml[u]] % mod;
		(f[son[u]] += 1LL * np * cnt % mod) %= mod;
		dfs2(son[u], cnt, np);
		for (auto v : G[u]) {
			if (v == fa[u] || v == son[u]) continue;
			int np = 1LL * p * (suml[u] - l[son[u]]) % mod * inv[suml[u]] % mod;
			(f[v] += 1LL * np * (cnt + 1) % mod) %= mod;
			dfs2(v, cnt + 1, np);
		}
	}
	void calculate() {
		getl(1);
		dfs2(1, 0, 1);
	}
	void dfs1(int u) { 
		if (u > n) {
			calculate();
			return ;
		}
		if (u != 1 && G[u].size() == 1) {
			dfs1(u + 1); return ;
		}
		for (auto v : G[u]) {
			if (v != fa[u]) {
				son[u] = v; dfs1(u + 1);
			} 
		}
	} 
	
	void solve() {
		dfs1(1);
		int sum = 0;
		for (int i = 1; i <= n; ++i)
			(sum += f[i]) %= mod, f[i] = 0;
		cout << sum << '\n';
	}
	/*
0 1
5
1 2
1 3
2 4
2 5
	*/
}; // 2^n * n 暴力 

namespace Sub2 {
	void solve() {
		cout << 0 << '\n';
	}
}; // 链 

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	init(500);
	int c, T;
	cin >> c >> T;
	while(T--) {
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v; cin >> u >> v;
			G[u].eb(v), G[v].eb(u);
		}
		if (c >= 6 && c <= 7) {
			Sub2::solve();
		} else {
			getfa(1, 0);
			Sub1::solve();
		}
		for (int i = 1; i <= n; ++i) G[i].clear();
	}
	return 0;
}
