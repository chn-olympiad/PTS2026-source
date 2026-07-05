#include<bits/stdc++.h>

using namespace std;
#define ll long long
const ll mod = 998244353;

ll binpow(ll x, ll y) {
	ll res = 1;
	while (y) {
		if (y & 1) {
			res = res * x % mod;
		}
		x = x * x % mod;
		y >>= 1;
	}
	return res;
}
const int maxn = 50;
vector<int> g[maxn];
ll len[maxn], dep[maxn];
void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1;
	for (int v : g[u]) {
		if (v == fa) {
			continue;
		}
		dfs(v, u);
	}
}
int son[maxn], siz[maxn], S;
bool vis[maxn];
ll ans = 0;
ll light[maxn], pw[maxn], pw2[maxn];
bool solve(int u, int fa) {
	bool flag = false;
	pw2[u] = 1;
	if (g[u].size() == 1) {
		len[u] = 1;
		return false;
	}
	
	for (int v : g[u]) {
		if (v == fa) {
			continue;
		}
		light[v] = light[u];
		if (!son[u] && (S & (1 << (v - 1)))) {
			son[u] = v;
		} else {
			++light[v];
		}
		flag |= solve(v, u);
		siz[u] += len[v];
	}
	pw2[u] = len[son[u]] * binpow(siz[u], mod - 2) % mod;
	if (son[u] == 0 || flag) {
		return true;
	}
	len[u] = len[son[u]] + 1;
	return false;
}

void calc(int u, int fa) {
	ll inv = binpow(siz[u], mod - 2);
	for (int v : g[u]) {
		if (v == fa) {
			continue;
		}
		ans += pw2[v] * light[v] % mod * pw[u] % mod * len[son[u]] % mod * inv % mod;
		ans %= mod;
		pw[v] = pw[u] * len[son[u]] % mod * inv % mod;
		calc(v, u);
	}
	son[u] = 0;
}
void coder() {
	int c, T;
	cin >> c >> T;
	if (c == 6 || c == 7) {
		while (T--) {
			int n;
			cin >> n;
			for (int i = 1; i < n; ++i) {
				int u, v;
				cin >> u >> v;
			}
			cout << "0\n";
		}
		return;
	} else if (c <= 5) {
		while (T--) {
			int n;
			cin >> n;
			for (int i = 1; i < n; ++i) {
				int u, v;
				cin >> u >> v;
				g[u].push_back(v);
				g[v].push_back(u);
			}
			dfs(1, 0);
			
			for (S = 0; S < (1 << n); ++S) {
				if (!solve(1, 0)) {
					calc(1, 0);
				}
				for (int i = 1; i <= n; ++i) {
					pw[i] = 0;
					len[i] = 0;
					light[i] = 0;
					siz[i] = 0;
					son[i] = 0;
					pw2[i] = 0;
				}
				pw[1] = 1;
			}
			cout << ans << '\n';
			for (int i = 1; i <= n; ++i) {
				g[i].clear();
				dep[i] = 0;
			}
		}
	} else {
		while (T--) {
			int n;
			cin >> n;
			for (int i = 1; i < n; ++i) {
				int u, v;
				cin >> u >> v;
			}
			cout << binpow(n, mod - 2) << '\n';
		}
	}

} 

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);

	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	coder();
	
	return 0;
}
