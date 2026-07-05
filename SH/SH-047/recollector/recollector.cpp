#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5007, Mod = 998244353;

bool St;
int c, t, n, p[N][N], ldp[N][N], rdp[N][N], sum, sz[N], inv[N];
vector<int> g[N];
int qpow(int a, int b = Mod - 2) {
	a %= Mod;
	int res = 1;
	while (b) {
		if (b & 1) res = res * a % Mod;
		a = a * a % Mod, b >>= 1;
	}
	return res;
}
int cnt1, cnt2, v1[N], tp1, v2[N], tp2, v3[N], tp3;
void Add(int &x, int y) {
	if ((x += y) >= Mod) x -= Mod;
}
void dfs(int u, int pa) {
	// cout << u << " ===> " << pa << endl;
	if (g[u].size() == 1 && u != 1) {
		sz[u] = 1, p[u][1] = 1;
		return ;
	}
	sz[u] = 1;
	for (auto v : g[u]) {
		if (v == pa) continue;
		dfs(v, u); sz[u] += sz[v];
	}
	for (int i = 0; i <= sz[u]; ++i, p[u][i] = 0) 
		for (int j = 0; j <= g[u].size(); ++j) ldp[i][j] = rdp[i][j] = 0;
	ldp[0][0] = rdp[0][0] = 1;
	int id = 1, siz = 0;
	for (auto v : g[u]) {
		if (v == pa) continue;
		tp1 = tp2 = 0;
		for (int i = 0; i <= siz; ++i)
			if (ldp[i][id - 1]) v1[++tp1] = i;
		for (int j = 1; j <= sz[v]; ++j)
			if (p[v][j]) v2[++tp2] = j;
		for (int I = 1; I <= tp1; ++I)
			for (int J = 1; J <= tp2; ++J) {
				int i = v1[I], j = v2[J];
				Add(ldp[i + j][id], ldp[i][id - 1] * p[v][j] % Mod); 
				// if (ldp[i + j][id]) cout << u << " - " << v << " " << i << " " << j << " " << id << endl;
			}
		siz += sz[v];
		++id;
	}
	id = 1, siz = 0;
	for (int I = g[u].size() - 1; ~I; --I) {
		int v = g[u][I];
		if (v == pa) continue;
		tp1 = tp2 = 0;
		for (int i = 0; i <= siz; ++i)
			if (rdp[i][id - 1]) v1[++tp1] = i;
		for (int j = 1; j <= sz[v]; ++j)
			if (p[v][j]) v2[++tp2] = j;
		for (int I = 1; I <= tp1; ++I)
			for (int J = 1; J <= tp2; ++J) {
				int i = v1[I], j = v2[J];
				Add(rdp[i + j][id], rdp[i][id - 1] * p[v][j] % Mod); 
				// if (ldp[i + j][id]) cout << u << " - " << v << " " << i << " " << j << " " << id << endl;
			}
		siz += sz[v];
		++id;
	}
	id = 1, siz = 0;
	int num = g[u].size() - (u != 1);
	for (auto v : g[u]) {
		if (v == pa) continue;
		int Pv = 0; tp1 = tp2 = tp3 = 0;
		for (int j = 1; j <= sz[v]; ++j) 
			if (p[v][j]) v1[++tp1] = j;
		for (int i = 0; i <= siz; ++i) 
			if (ldp[i][id - 1]) v2[++tp2] = i;
		for (int k = 0; k <= sz[u] - siz - sz[v]; ++k) 
			if (rdp[k][num - id]) v3[++tp3] = k;
		for (int J = 1; J <= tp1; ++J) {
			for (int I = 1; I <= tp2; ++I) {
				for (int K = 1; K <= tp3; ++K) {
					int j = v1[J], i = v2[I], k = v3[K];
					int pv = j * inv[i + j + k] % Mod * ldp[i][id - 1] % Mod * p[v][j] % Mod * rdp[k][num - id] % Mod;
					Add(p[u][j + 1], pv), Add(Pv, pv);
					// cout << pv << endl;
				}
			}
		}
		Add(sum, sz[v] * (Mod + 1 - Pv) % Mod);
		siz += sz[v], ++id;
	}

}
bool En;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	// cerr << (&En - &St) / 1024. / 1024 << "MiB\n";
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	for (int i = 1; i < N; ++i) inv[i] = qpow(i);
	while (t--) {
		cin >> n;
		for (int i = 1; i <= n; ++i) {
			g[i].clear();
		}
		for (int i = 1, u, v; i < n; ++i) {
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		sum = 0;
		dfs(1, 0);
		cout << (sum % Mod + Mod) % Mod << endl;
	}
	// cerr << cnt1 << ' ' << cnt2 << endl;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
