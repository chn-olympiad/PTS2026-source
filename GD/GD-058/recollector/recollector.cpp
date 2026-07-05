#include <iostream>
#include <cstring>
#include <algorithm>
#include <queue>
#include <ctime>
#define int long long
#define x first
#define y second
using namespace std;
typedef pair<int, int> PII;
const int N = 5010, mod = 998244353;

bool Mst;
int n, f[N][N], g[N], h[N], back[N], sz[N], rsz, inv[N], ans, mdep[N];
int qmi(int a, int b) {
	int res = 1;
	while(b) {
		if(b & 1) res = res * a % mod;
		a = a * a % mod, b >>= 1;
	}
	return res;
}
vector<int> G[N];
void dfs(int u, int fa) {
	sz[u] = 1;
	for(int j = 0; j <= n; j ++) f[u][j] = 0;
	if(u != 1 && G[u].size() == 1) {
		f[u][1] = 1, mdep[u] = 1;
		return ;
	}
	for(auto v : G[u])
		if(v != fa) dfs(v, u), mdep[u] = max(mdep[u], mdep[v] + 1), sz[u] += sz[v];
	for(auto v : G[u]) {
		if(v == fa) continue;
		g[0] = 1;
		for(int i = 1; i <= n; i ++) g[i] = 0;
		int tmp = v;
		rsz = 1;
		for(auto v : G[u]) {
			if(v == fa || v == tmp) continue;
			for(int j = 0; j <= rsz; j ++) back[j] = g[j], g[j] = 0;
			for(int j = 0; j <= rsz; j ++) {
				for(int k = 0; k <= sz[v]; k ++) {
					g[j + k] = (g[j + k] + back[j] * f[v][k]) % mod;
				}
			}
			rsz += sz[v];
		}
		basic_string<int> non0;
		for(int k = 0; k <= sz[u]; k ++) if(g[k]) non0.push_back(k);
		for(int j = 0; j <= mdep[v]; j ++) {
			h[j] = 0;
			int cnt = 0;
			for(auto k : non0) {
				h[j] = (h[j] + inv[k + j] * g[k]);
				cnt ++;
				if(cnt == 8) h[j] %= mod, cnt = 0;
			}
			h[j] %= mod;
			h[j] = (h[j] * j) % mod;
		}
		for(int j = 1; j <= mdep[v]; j ++)
			f[u][j + 1] = (f[u][j + 1] + f[v][j] * h[j]) % mod;
		for(int j = 1; j <= mdep[v]; j ++) {
//			cout << u << " -> " << v << ' ' << j << " -- " << f[v][j] << ' ' << h[j] << ' ' << sz[v] << ' ' << (1 - f[v][j] * h[j] % mod + mod) % mod << '\n';
			ans = (ans + f[v][j] * (1 - h[j] % mod) % mod * sz[v]) % mod;
//			cout << "ANS "<< ans << '\n';
		}
	}
//	cout << u << ": \n";
//	for(int j = 1; j <= G[u].size(); j ++) cout << f[u][j] << ' '; cout << '\n';
}
void work() { // clear!!!
	cin >> n;
	ans = 0;
	for(int i = 1; i <= n; i ++) G[i].clear();
	for(int i = 1, a, b; i < n; i ++) {
		cin >> a >> b;
		G[a].push_back(b), G[b].push_back(a);
	}
	dfs(1, 0);
	cout << (ans + mod) % mod << '\n';
}

bool Med;
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	for(int i = 1; i < N; i ++) inv[i] = qmi(i, mod - 2);
	clock_t stt = clock();
	cerr << abs(&Mst - &Med) / 1048576. << "Mb\n";
	ios::sync_with_stdio(0), cin.tie(0);
	int c, T; cin >> c >> T;
	while(T --) work();
	cerr << (1.0 * clock() - stt) / CLOCKS_PER_SEC << "s\n";
	return 0;
}
