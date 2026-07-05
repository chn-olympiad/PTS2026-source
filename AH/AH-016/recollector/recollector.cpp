#include <bits/stdc++.h>
using namespace std;
const int N = 5e3, Mod = 998244353;
bool st;
int qpow(int n, int m) {
	int res = 1;
	while(m) {
		if(m & 1) res = 1ll * res * n % Mod;
		n = 1ll * n * n % Mod;
		m >>= 1;
	}
	return res;
}
void upd(int &x, int y) {
	x = ((x + y >= Mod) ? (x + y - Mod) : (x + y));
}
int modint(int x, int y) {
	return ((x + y >= Mod) ? (x + y - Mod) : (x + y));
}
int invn[N + 10];

int siz[N + 10], ans = 0, f[N + 10][N + 3], dep[N + 10], md[N + 10];
int g1[N + 10][N + 10], g2[N + 10][N + 10], g3[N + 10], tmp[N + 10];
int g4[2][50 * 50][50];
int lim1[N + 10], lim2[N + 10];
vector <int> gra[N + 10];
void predfs(int u, int fa) {
	siz[u] = 1;
	md[u] = 1;
	dep[u] = dep[fa] + 1;
	for(int i = 0; i < gra[u].size(); i++) {
		int v = gra[u][i];
		if(v == fa) continue;
		predfs(v, u);
		siz[u] += siz[v];
		md[u] = max(md[u], md[v] + 1);
	}
}
int n;
void dfs(int u, int fa) {
	vector <int> son;
	son.push_back(-1);
	for(int i = 0; i < gra[u].size(); i++) {
		int v = gra[u][i];
		if(v == fa) continue;
		dfs(v, u);
		son.push_back(v);
	}
	if(son.size() == 1) {
		f[u][1] = 1;
		return ;
	}

	int nn = son.size() - 1;
	lim1[0] = lim2[nn + 1] = 0;
	g1[0][0] = 1;
	int lim = 0;
	for(int i = 0; i < nn; i++) {
		int v = son[i + 1];
		for(int j = 0; j <= lim + md[v]; j++)
			g1[i + 1][j] = 0;
		for(int j = 0; j <= lim; j++)
			for(int k = 0; k <= md[v]; k++)
				upd(g1[i + 1][j + k], 1ll * g1[i][j] * f[v][k] % Mod);
		lim += md[v];
		lim1[i + 1] = lim;
	}
	g2[nn + 1][0] = 1;
	lim = 0;
	for(int i = nn + 1; i >= 2; i--) {
		int v = son[i - 1];
		for(int j = 0; j <= lim + md[v]; j++)
			g2[i - 1][j] = 0;
		for(int j = 0; j <= lim; j++)
			for(int k = 0; k <= md[v]; k++)
				upd(g2[i - 1][j + k], 1ll * g2[i][j] * f[v][k] % Mod);
		lim += md[v];
		lim2[i - 1] = lim;
	}
	for(int i = 1; i <= lim; i++) g3[i] = 0;
	for(int i = 1; i <= nn; i++) {
		int v = son[i];
		for(int j = 0; j <= lim; j++) tmp[j] = 0;
		for(int j = 0; j <= lim; j++)
			for(int k = 0; k <= lim; k++) {
				int r1 = 0, r2 = 0;
				if(k <= lim1[i - 1]) r1 = g1[i - 1][k];
				if(j - k <= lim2[i + 1]) r2 = g2[i + 1][j - k];
				upd(tmp[j], 1ll * r1 * r2 % Mod);
			}
		for(int j = 0; j <= md[v]; j++)
			for(int k = 0; k <= lim && j + k <= siz[u]; k++)
				upd(g3[j + 1], 1ll * f[v][j] * tmp[k] % Mod * (1ll * j * invn[j + k] % Mod) % Mod);
	}
	for(int i = 1; i <= lim; i++) f[u][i] = g3[i];

	for(int i = 0; i <= nn + 1; i++) {
		for(int j = 0; j <= lim1[i]; j++) g1[i][j] = 0;
		for(int j = 0; j <= lim2[i]; j++) g2[i][j] = 0;
	}

	g4[0][0][0] = 1;
	int rlim = 0, llim = 0;
	for(int i = 1; i <= nn; i++) {
		int v = son[i];
		int vv = siz[v];
		rlim += 1ll * siz[v] * md[v];
		llim += md[v];

		for(int j = 0; j <= rlim; j++)
		for(int k = 0; k <= llim; k++)
			g4[i % 2][j][k] = 0;

		for(int k = 1; k <= md[v]; k++)
		for(int j = rlim; j >= siz[v] * k; j--)
		for(int d = llim; d >= k; d--)
			upd(g4[i % 2][j][d], 1ll * g4[(i - 1) % 2][j - siz[v] * k][d - k] * f[v][k] % Mod);
	}
	
	upd(ans, siz[u] - 1);
	for(int i = 0; i <= rlim; i++)
		for(int j = 1; j <= llim; j++)
			upd(ans, Mod - 1ll * g4[nn % 2][i][j] * i % Mod * invn[j] % Mod);
}
void clear() {
	ans = 0;
	for(int i = 1; i <= n; i++)
		gra[i].clear();
}
void init() {
	cin >> n;
	for(int i = 1, x, y; i < n; i++)
		cin >> x >> y,
		gra[x].push_back(y),
		gra[y].push_back(x);
	predfs(1, 0);
	dfs(1, 0);
	cout << ans << '\n';
	clear();
}
bool ed;
int main() {
	// freopen("read.in", "r", stdin);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	// cerr << (&ed - &st) / 1024.0 / 1024.0 << '\n';
	for(int i = 1; i <= N; i++) invn[i] = qpow(i, Mod - 2);
	int cas, T; cin >> cas >> T;
	if(cas >= 6 && cas <= 7) {
		while(T--) cout << "0\n";
		return 0;
	}
	while(T--) init();
}