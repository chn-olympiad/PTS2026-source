// SN-0034 Wu Yuyin xatyz 
// by 0x0F
#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define debug(x) cerr << #x << ": " << x << '\n';
const int inf = 0x3f3f3f3f3f3f3f3fll;
const int mod = 998244353;
inline int qpow(int a, int b) {
	int ans = 1;
	while (b) {
		if (b & 1) ans = ans * a % mod;
		a = a * a % mod, b >>= 1;
	}
	return ans;
}
int n;
struct Edge {
	int to, next;
} edge[10010];
int head[5010], tot;
int siz[5010], elen[5010];
int dep[5010], lo[5010], hi[5010], px;
int mnd[5010], mxd[5010], fr[5010];
int p[5010], fe[5010];
vector<int> dp; 
void init() {
	for (int i = 1; i <= n; i++) head[i] = 0;
	for (int i = 1; i <= tot; i++) edge[i].to = edge[i].next = 0;
	tot = 0;
	for (int i = 1; i <= n; i++) siz[i] = elen[i] = 0;
	for (int i = 1; i <= n; i++) dep[i] = 0;
	for (int i = 1; i <= n; i++) mnd[i] = inf, mxd[i] = -inf;
	for (int i = 1; i <= n; i++) p[i] = fe[i] = 0;
	for (int i = 1; i <= n; i++) lo[i] = hi[i] = fr[i] = 0;
}
void add(int u, int v) {
	edge[++tot].to = v;
	edge[tot].next = head[u], head[u] = tot;
}
void dfs0(int u, int fa) {
	siz[u] = 1, dep[u] = dep[fa] + 1;
	for (int i = head[u]; i; i = edge[i].next) {
		int v = edge[i].to;
		if (v == fa) continue;
		dfs0(v, u);
		siz[u] += siz[v];
	}
	if (siz[u] == 1) mnd[u] = mxd[u] = dep[u];
	for (int i = head[u]; i; i = edge[i].next) {
		int v = edge[i].to;
		if (v == fa) continue;
		mnd[u] = min(mnd[u], mnd[v]);
		mxd[u] = max(mxd[u], mxd[v]);
	}
	lo[u] = mnd[u] - dep[u] + 1, hi[u] = mxd[u] - dep[u] + 1;
}
void dfs1(int u, int fa) {
	if (siz[u] == 1) dp[fr[u]] = 1, elen[u] = 1;
	int sume = 0;
	for (int i = head[u]; i; i = edge[i].next) {
		int v = edge[i].to;
		if (v == fa) continue;
		dfs1(v, u);
		sume = (sume + elen[v]) % mod;	
	}
	for (int i = head[u]; i; i = edge[i].next) {
		int v = edge[i].to;
		if (v == fa) continue;
		for (int x = lo[v]; x <= hi[v]; x++) {
			int pos = x - lo[v] + fr[v];
			int ts = x * qpow((x + sume - elen[v] + mod) % mod, mod - 2) % mod;
			ts = ts * dp[pos] % mod;
			p[v] = (p[v] + ts) % mod;
		}
		elen[u] = (elen[u] + (elen[v] + 1) * p[v] % mod) % mod;
		for (int x = lo[v] + 1; x <= hi[v] + 1; x++) {
			int pos = x - lo[u] + fr[u], ppos = x - lo[v] + fr[v] - 1;
			dp[pos] = (dp[pos] + dp[ppos] * p[v] % mod) % mod;
		}
	}
}
void dfs2(int u, int fa) {
	for (int i = head[u]; i; i = edge[i].next) {
		int v = edge[i].to;
		if (v == fa) continue;
		fe[v] = fe[u] * p[v] % mod;
		fe[v] = (fe[v] + (mod + 1 - p[v]) * (fe[u] + 1) % mod) % mod;
		dfs2(v, u);
	}
}
void solve() {
	cin >> n;
	init();
	for (int i = 1; i < n; i++) {
		int u, v; cin >> u >> v;
		add(u, v), add(v, u);
	}
	dfs0(1, 0);
	px = 1;
	for (int i = 1; i <= n; i++) {
		fr[i] = px;
		px += hi[i] - lo[i] + 1; 
	}
	dp.resize(px + 5, 0); 
	dfs1(1, 0);
	dfs2(1, 0);
	int ans = 0;
	for (int i = 1; i <= n; i++) ans = (ans + fe[i]) % mod;
	cout << ans << '\n';
}
signed main() {
//	wtf name = recollector
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios :: sync_with_stdio(0);
	int c, T = 1;
	cin >> c >> T;
	while (T--) solve();
	return 0;
}
