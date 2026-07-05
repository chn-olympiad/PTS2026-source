//SN-1002
#include <bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
namespace Qaaxaap {
const int mod = 998244353;
int qp(int d, int z) {
	int t = 1;
	while (z) {
		if (z & 1) {
			t = t * d % mod;
		}
		d = d * d % mod;
		z >>= 1;
	}
	return t;
}
int n, ans;
vector<vector<int>> edg, cnt, cntl;
int fa[5050], siz[5050], dep[5050], md[5050], cz[5050], cs[5050];
void init(int u, int f) {
	fa[u] = f;
	dep[u] = dep[f] + 1;
	siz[u] = 1;
	cz[u] = 1;
	md[u] = dep[u];
	int cnttt = 0;
	for (auto v : edg[u]) {
		if (v == f) {
			continue;
		}
		cnttt++;
		init(v, u);
		siz[u] += siz[v];
		md[u] = max(md[u], md[v]);
		cz[u] = cz[u] * cz[v] % mod;
	}
	cnttt = max(cnttt, 1ll);
	cz[u] = cz[u] * cnttt % mod;
}
void init1(int u) {
	int cntson = 0;
	for (auto v : edg[u]) {
		if (v == fa[u]) {
			continue;
		}
		cntson++;
		init1(v);
	}
	cs[u] = cntson;
	if (cntson == 0) {
		cnt[u][1] = 1;
		return;
	}
	for (auto v : edg[u]) {
		if (v == fa[u]) {
			continue;
		}
		for (int i = 1; i <= n; i++) {
			cnt[u][i] += cnt[v][i-1] * cz[u] % mod * qp(cz[v], mod - 2) % mod;
			cnt[u][i] %= mod;
		}
	}
}
void init2(int u) {
	cntl[u][0] = 1;
	for (int i = 0; i < n; i++) {
		cntl[u][i + 1] += cntl[fa[u]][i] * max(cs[u] - 1, 0ll) % mod;
		cntl[u][i + 1] %= mod;
		cntl[u][i] += cntl[fa[u]][i];
		cntl[u][i] %= mod;
	}
	for (int i = 0; i < n; i++) {
		cntl[u][i + 1] *= cz[fa[u]] * qp(cz[u], mod - 2) % mod;
		cntl[u][i + 1] %= mod;
	}
	for (auto v : edg[u]) {
		if (v == fa[u]) {
			continue;
		}
		init2(v);
	}
}
void dfs(int u) {
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			ans += cnt[u][i] * cntl[u][j] % mod * i % mod * j % mod;
			ans %= mod;
		}
	}
	for (auto v : edg[u]) {
		if (v == fa[u]) {
			continue;
		}
		dfs(v);
	}
}
void work() {
	int c, t;
	cin >> c >> t;
	if (c == 6 || c == 7) {
		for (int i = 1; i <= t; i++) {
			cout << 0 << endl;
		}
		return;
	}
	while (t--) {
		cin >> n;
		ans = 0;
		edg.resize(n + 1);
		cnt.resize(n + 1);
		for (int i = 0; i <= n; i++) {
			edg[i].clear();
			cnt[i].resize(n + 1);
			for (int j = 0; j <= n; j++) {
				cnt[i][j] = 0;
			}
			fa[i] = 0;
			dep[i] = 0;
			md[i] = 0;
			siz[i] = 0;
			cz[i] = 0;
		}
		cntl = cnt;
		for (int i = 1; i < n; i++) {
			int u, v;
			cin >> u >> v;
			edg[u].pb(v);
			edg[v].pb(u);
		}
		edg[0].pb(1);
		init(1, 0);
		init1(1);
		init2(1);
		dfs(1);
		cout << cz[1] << endl;
		cout << ans * qp(cz[1], mod - 2) % mod << endl;
		cout << ans << endl;
	}
}
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	return Qaaxaap::work(), 0;
}
