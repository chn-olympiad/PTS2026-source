#include <bits/stdc++.h>

using namespace std;

const int mod = 998244353;

int c, T;
int n;
vector<int> e[5010];
int f[5010][5010];
int g[5010][5010];
int p[5010][5010];
int tmp[5010], tmpf[5010], inv[5010];
int Lim_1[5010], Lim_2[5010];
int ans[5010], dep[5010];
vector<int> tg[5010][5010];

int power(int a, int b) {
	int res = 1;
	for (; b; b >>= 1, a = 1ll * a * a % mod)
		if (b & 1) res = 1ll * a * res % mod;
		
	return res;
}

void dfs(int u, int fa) {
	Lim_1[u] = 1;
	Lim_2[u] = 0;
	f[u][1] = 1;
	g[u][0] = 1;

	int son = 0;
	int sz = 0;
	for (auto v : e[u]) {
		if (v != fa) {
			dfs(v, u);
			sz += Lim_1[v];
		}
	}
	
//	cout << u << "???????" << endl;
	
//	cout << sz << endl;
	
	for (auto v : e[u]) {
		if (v != fa) {
			++son;
			for (int i = 0; i <= sz; ++i) tg[u][i].push_back(g[u][i]);
			for (int i = 0; i <= Lim_2[u] + Lim_1[v]; ++i) tmp[i] = 0;
			for (int i = 0; i <= Lim_2[u]; ++i) {
				for (int j = 1; j <= Lim_1[v]; ++j) {
					tmp[i + j] = (1ll * tmp[i + j] + 1ll * g[u][i] * f[v][j]) % mod;
				}
			}
			for (int i = 0; i <= Lim_2[u] + Lim_1[v]; ++i) g[u][i] = tmp[i];

			for (int i = 0; i < son - 1; ++i) {
				for (int j = 0; j <= Lim_2[u] + Lim_1[v]; ++j) tmp[j] = 0;

				for (int j = 0; j <= Lim_2[u]; ++j) {
					for (int k = 1; k <= Lim_1[v]; ++k) {
//						cout << tg[u][j][i] << ' ' << 
						tmp[j + k] = (1ll * tmp[j + k] + 1ll * tg[u][j][i] * f[v][k]) % mod;
					}
				}
	
				for (int j = 0; j <= Lim_2[u] + Lim_1[v]; ++j) tg[u][j][i] = tmp[j];
			}

			Lim_2[u] += Lim_1[v];
		}
	}
	
//	cout << u << ' ' << Lim_2[u] << ' ' << Lim_1[u] << endl;
//	cout << "++++++++++++" << endl;
//	for (int i = 0; i <= Lim_2[u]; ++i) cout << g[u][i] << ' ';
//	cout << endl;

	son = 0;
	for (auto v : e[u]) {
		if (v != fa) {
			++son;
			if (son == 1) f[u][1] = 0;
			
//			for (int i = 0; i <= Lim_2[u]; ++i) tmp[i] = 0;
//			for (int i = 0; i <= Lim_2[u]; ++i) {
//				for (int j = 1; j <= Lim_1[v] && j <= i; ++j) {
//					tmp[i - j] = (1ll * tmp[i - j] + 1ll * g[u][i] * power(f[v][j], mod - 2)) % mod;
////					cout << f[v][j] << ' ' << tmp[i - j] << ' ' << g[u][i] << "\n";
//				}
//			}

			Lim_2[u] -= Lim_1[v];
			
//			cout << "___" << u << ' ' << Lim_2[u] << ' ' << Lim_1[v] << endl;

			for (int i = 1; i <= Lim_1[v]; ++i) {
				for (int j = 0; j <= Lim_2[u]; ++j) {
//					cout << "?" << i << ' ' << j << ' ' << u << ' ' << v << ' ' << f[v][i] << ' ' << tg[u][j][son - 1] << endl;
					f[u][i + 1] = (1ll * f[u][i + 1] + 1ll * f[v][i] * tg[u][j][son - 1] % mod * i % mod * inv[j + i]) % mod;
					ans[v] = (1ll * ans[v] + 1ll * f[v][i] * tg[u][j][son - 1] % mod * i % mod * inv[j + i]) % mod;
				}
			}

			Lim_1[u] = max(Lim_1[u], Lim_1[v] + 1);
			Lim_2[u] += Lim_1[v];
		}
	}
}

void dfs2(int u, int fa) {
	for (auto v : e[u]) {
		if (v != fa) {
			for (int j = 0; j <= dep[u]; ++j) {
				p[v][j] = (1ll * p[v][j] + 1ll * p[u][j] * ans[v]) % mod;
				p[v][j + 1] = (1ll * p[v][j + 1] + 1ll * p[u][j] * (1 - ans[v] + mod)) % mod;
//				cout << v << ' ' << ans[v] << ' ' << (1 - ans[v] + mod) << ' ' << p[v][j + 1] << endl;
			}

			dep[v] = dep[u] + 1;
			dfs2(v, u);
		}
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	for (int i = 1; i <= 5000; ++i) {
		inv[i] = power(i, mod - 2);
	}
	
//	cout << 2 * inv[3] % mod << endl;
//	cout << 1 * inv[3] % mod << endl;
//	cout << 1 * inv[2] % mod << endl;
//	cout << 1 * inv[4] % mod << endl;

	cin >> c >> T;
	while (T--) {
		cin >> n;
		for (int i = 1; i <= n; ++i) e[i].clear();

		for (int i = 0; i <= n; ++i) {
			tmp[i] = tmpf[i] = Lim_1[i] = Lim_2[i] = ans[i] = 0;
			for (int j = 0; j <= n; ++j) f[i][j] = p[i][j] = g[i][j] = 0, vector<int>().swap(tg[i][j]);
		}
		for (int i = 1; i < n; ++i) {
			int u, v; cin >> u >> v;
			
			e[u].push_back(v);
			e[v].push_back(u); 
		}

		dfs(1, 0);
		p[1][0] = 1;
		dfs2(1, 0);

		int res = 0;
		for (int i = 1; i <= n; ++i) {
//			cout << i << ' ' << ans[i] << endl;
			int sum = 0;
			for (int j = 0; j <= dep[i]; ++j) {
				sum = (1ll * sum + 1ll * j * p[i][j]) % mod;
//				cout << p[i][j] << "\n";
			}

			res += sum;
			if (res >= mod) res -= mod;
		}

		cout << res << "\n";
	}

	return 0;
}
