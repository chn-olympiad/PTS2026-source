#include <bits/stdc++.h>
using namespace std;

#define mod 998244353
#define ll long long

ll qpow(ll a, ll x, ll m = mod) {
	ll ans = 1;
	while (x) {
		if (x & 1) {
			ans = ans * a % m;
		}
		x >>= 1;
		a = a * a % m;
	}
	return ans;
}

ll inv[5005];

vector<int> graph[505];
int f[505][505][505];
ll p[505][505];
ll tmp[505][505];
int L[505], S[505];
// f[u][len][sum] or f[u][i][s]

void dfs(int u, int fa = -1) {
	f[u][1][0] = 1;
	L[u] = 1, S[u] = 0;
	for (int v : graph[u]) {
		if (v != fa) {
			dfs(v, u);
			for (int i = 0; i <= max(L[u], L[v] + 1); i++) {
				for (int s = 0; s <= S[u] + L[v]; s++) {
					tmp[i][s] = 0;
				}
			}
			for (int i = 0; i <= L[u]; i++) {
				for (int s = 0; s <= S[u]; s++) {
					for (int vi = 0; vi <= L[v]; vi++) {
						tmp[i][s + vi] += p[v][vi] * f[u][i][s] % mod * s % mod * inv[s + vi] % mod;
						tmp[vi + 1][s + vi] += p[v][vi] * f[u][i][s] % mod * vi % mod * inv[s + vi] % mod;
					}
				}
			}
			for (int i = 0; i <= max(L[u], L[v] + 1); i++) {
				for (int s = 0; s <= S[u] + L[v]; s++) {
					f[u][i][s] = tmp[i][s] % mod;
				}
			}
			L[u] = max(L[u], L[v] + 1);
			S[u] += L[v];
		}
	}
	for (int i = 0; i <= L[u]; i++) {
		for (int s = 0; s <= S[u]; s++) {
			// cerr << u << " " << i << " " << s << " " << f[u][i][s] << endl;
			p[u][i] += f[u][i][s];
		}
		p[u][i] %= mod;
	}
}

int sz[505];
ll ans = 0;

void dfs2(int u, int fa = -1) {
	f[u][0][0] = 1;
	sz[u] = 1;
	L[u] = 1, S[u] = 0;
	vector<int> child;
	child.push_back(0);
	for (int v : graph[u]) {
		if (v != fa) {
			dfs2(v, u);
			sz[u] += sz[v];
			child.push_back(v);
			for (int i : child) {
				for (int s = 0; s <= S[u] + L[v]; s++) {
					tmp[i][s] = 0;
				}
			}
			child.pop_back();
			for (int i : child) {
				for (int s = 0; s <= S[u]; s++) {
					for (int vi = 0; vi <= L[v]; vi++) {
						tmp[i][s + vi] += p[v][vi] * f[u][i][s] % mod * s % mod * inv[s + vi] % mod;
						tmp[v][s + vi] += p[v][vi] * f[u][i][s] % mod * vi % mod * inv[s + vi] % mod;
					}
				}
			}
			child.push_back(v);
			for (int i : child) {
				for (int s = 0; s <= S[u] + L[v]; s++) {
					f[u][i][s] = tmp[i][s] % mod;
				}
			}
			L[u] = max(L[u], L[v] + 1);
			S[u] += L[v];
		}
	}
	ans += (sz[u] - 1);
	for (int v : graph[u]) {
		if (v != fa) {
			for (int s = 0; s <= S[u]; s++) {
				(ans += mod - 1ll * f[u][v][s] * sz[v] % mod) %= mod;
			}
		}
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	for (int i = 1; i <= 5003; i++) {
		inv[i] = qpow(i, mod - 2, mod);
	}
	int C, t;
	scanf("%d %d", &C, &t);
	while (t--) {
		int n;
		scanf("%d", &n);
		for (int i = 1; i <= n; i++) {
			graph[i].clear();
		}
		for (int i = 1; i < n; i++) {
			int u, v;
			scanf("%d %d", &u, &v);
			graph[u].push_back(v);
			graph[v].push_back(u);
		}
		memset(f, 0, sizeof f);
		memset(p, 0, sizeof p);
		dfs(1);
		memset(f, 0, sizeof f);
		ans = 0;
		dfs2(1);
		printf("%lld\n", ans);
	}
}