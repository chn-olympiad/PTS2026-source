#include <bits/stdc++.h>
using namespace std;

const int N = 5010, mod = 998244353;
int tid, T, n, f[N][N], ans, siz[N], lim[N], g[N][N], h[N][N];
int inv[N];
vector<int> e[N];
void add(int &x, long long y) {x = (x + y) % mod; }

void dfs(int x, int fa) {
	if (x != 1 && e[x].size() == 1) {
		siz[x] = 1, f[x][1] = 1; return;
	}
	siz[x] = 1;
	for (auto y : e[x]) if (y != fa) {
		dfs(y, x);
		lim[y] = siz[x], siz[x] += siz[y];
	}
	g[0][0] = 1; int z = 0;
	for (auto y : e[x]) if (y != fa) {
		for (int i=0; i<=lim[y]; ++i) if (g[z][i])
			for (int j=0; j<=siz[y]; ++j) add(g[y][i + j], 1ll * g[z][i] * f[y][j]);
		// printf("x %d y %d, g: ", x, y);
		// for (int i=0; i<=lim[y]+siz[y]; ++i) printf("%d ", g[y][i]);
		// putchar(10);
		z = y;
	}
	for (int i=1; i<=siz[x]; ++i) h[z][i] = inv[i];
	for (int k=e[x].size()-1; ~k; --k) {
		int y = e[x][k];
		if (y == fa || y == z) continue;
		for (int i=0; i<=lim[z]; ++i)
			for (int j=0; j<=siz[z]; ++j) add(h[y][i], 1ll * h[z][i + j] * f[z][j]);
		// printf("x %d y %d, h: ", x, y);
		// for (int i=0; i<=lim[z]; ++i) printf("%d ", h[y][i]);
		// putchar(10);
		z = y;
	}
	z = 0;
	for (auto y : e[x]) if (y != fa) {
		for (int i=0; i<=lim[y]; ++i) if (g[z][i])
			for (int j=0; j<=siz[y]; ++j) {
				int p = 1ll * g[z][i] * f[y][j] % mod * h[y][i + j] % mod * j % mod;
				add(f[x][j + 1], p), add(ans, 1ll * p * (siz[x] - 1 - siz[y]));
			}
		z = y;
	}
	// printf("x %d: ", x);
	// for (int i=0; i<=siz[x]; ++i) printf("%d ", f[x][i]); putchar(10);
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios :: sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> tid >> T;
	while (T--) {
		cin >> n;
		memset(f, 0, sizeof(f)), memset(g, 0, sizeof(g)), memset(h, 0, sizeof(h));
		inv[1] = 1;
		for (int i=2; i<=n; ++i) inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
	//	for (int i=1; i<=n; ++i) assert(1ll * inv[i] * i % mod == 1);
		for (int i=1; i<=n; ++i) e[i].clear();
		for (int i=1; i<n; ++i) {
			int u, v; cin >> u >> v; e[u].push_back(v), e[v].push_back(u);
		}
		ans = 0;
		dfs(1, 0);
		cout << ans << "\n";
	}
	return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/