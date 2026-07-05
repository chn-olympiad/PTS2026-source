#include <bits/stdc++.h>
using namespace std;
const int N = 5005;
const int mod = 998244353;
#define debug(x) cerr << #x << "=" << x << endl 

//bool MemoryST = true;

void add(int &x, int y) {
	((x += y) >= mod) && (x -= mod);
}
void sub(int &x, int y) {
	((x -= y) < 0) && (x += mod);
}

int n, inv[N] = {0};

void init() {
	inv[1] = 1;
	for (int i = 2; i <= n; i++) inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;//, cerr << i << " inv=" << inv[i] << endl;
}

vector<int> e[N];
int sz[N] = {0}, dep[N] = {0};
int f[N][N] = {{0}};
int g[N][N] = {{0}};
int h[N] = {0}, h2[N] = {0};

int a[N] = {0};
int ans = 0;

//int chk = 0;

void dfs(int x, int pr) {
	sz[x] = 1, dep[x] = 1;
	for (auto i: e[x])
		if (i != pr) {
			dfs(i, x);
			sz[x] += sz[i];
			dep[x] = max(dep[x], dep[i] + 1);
		}
	int len = 0, tot = 0;
	for (auto i: e[x])
		if (i != pr) {
			a[++len] = i;
			tot += dep[i];
		}
	if (len == 0) {
		f[x][1] = 1;
		return;
	}
	for (int i = 1; i <= tot; i++) g[len + 1][i] = 1;
	for (int i = len; i >= 1; i--) {
		for (int j = 1; j <= tot - dep[a[i]]; j++) g[i][j] = 0;
		for (int j = 1; j <= tot; j++) 
			if (g[i + 1][j]) {
				for (int k = max(1, j + dep[a[i]] - tot); k <= j && k <= dep[a[i]]; k++)
					add(g[i][j - k], 1ll * g[i + 1][j] * f[a[i]][k] % mod * (j - k) % mod * inv[j] % mod);//, ++chk;
			}
		tot -= dep[a[i]];
	}
	h[0] = 1;
	for (int i = 1; i <= dep[x] + 1; i++) f[x][i] = 0; 
	for (int i = 1; i <= len; i++) {
		int res = 0;//重链的概率和 
		for (int j = 0; j <= tot; j++) 
			if (h[j]) {
				for (int k = 1; k <= dep[a[i]]; k++) {
					int val = 1ll * h[j] * g[i + 1][j + k] % mod * f[a[i]][k] % mod * k % mod * inv[j + k] % mod;
					
			//		fprintf(stderr, "a[i]=%d, j=%d, k=%d, val=%d\n", a[i], j, k, val);
					
					add(res, val);
					add(f[x][k + 1], val);
				}
			}
	//	debug(res);
		res = (1 - res + mod) % mod;
		add(ans, 1ll * sz[a[i]] * res % mod);
		for (int j = 0; j <= tot + dep[a[i]]; j++) h2[j] = 0;
		for (int j = 0; j <= tot; j++)
			if (h[j])
				for (int k = 1; k <= dep[a[i]]; k++)
					add(h2[j + k], 1ll * h[j] * f[a[i]][k] % mod);
		tot += dep[a[i]];
		for (int j = 0; j <= tot; j++) h[j] = h2[j];
	}
	
//	fprintf(stderr, "x=%d, dep=%d\n", x, dep[x]);
//	for (int i = 1; i <= dep[x]; i++) fprintf(stderr, "f[%d] = %d\n", i, f[x][i]);
//	debug(ans);
	
	return;
}

void slv() {
	scanf("%d", &n);
	init();
	for (int i = 1; i <= n; i++) e[i].clear();
	for (int i = 1, u, v; i < n; i++) {
		scanf("%d%d", &u, &v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	ans = 0;
	dfs(1, 0);
	printf("%d\n", ans);
//	cerr << dep[1] << endl; 
//	cerr << ans << endl; 
//	cerr << chk << endl;
//	exit(0);
}

//bool MemoryEd = true;

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int _cid, T;
	scanf("%d%d", &_cid, &T);
	while (T--) slv();
	//cerr << 1.0 * (&MemoryST - &MemoryEd) / 1024 << endl;
	return 0;
} 
