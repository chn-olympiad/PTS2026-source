#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
int c, t, n, to[10005], nxt[10005], to_fa[5005], hd[5005], ecnt, sz[5005], prob[5005][5005];
int sonc[5005], pref[5005][5005], suff[5005][5005], fin[5005], inv[5005], ovo[5005], len[5005][2];
void addedge(int u, int v) {
	to[++ecnt] = v;
	nxt[ecnt] = hd[u];
	hd[u] = ecnt;
}
void dfs(int u, int f) {
	for(int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if(v == f) {
			continue;
		}
		dfs(v, u);
	}
	sonc[0] = 0;
	for(int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if(v == f) {
			continue;
		}
		sz[u] += sz[v];
		++sonc[0];
		sonc[sonc[0]] = v;
		ovo[u] = max(ovo[u], ovo[v]);
	}
	++sz[u];
	++ovo[u];
	pref[0][0] = 1;
	for(int i = 1, cur = 0; i <= sonc[0] - 1; ++i) {
		for(int j = 1; j <= sz[u] - 1; ++j) {
			pref[i][j] = 0;
		}
		for(int j = 0; j <= cur; ++j) {
			for(int k = 1; k <= ovo[sonc[i]]; ++k) {
				pref[i][j + k] += pref[i - 1][j] * prob[sonc[i]][k] % mod;
				pref[i][j + k] %= mod;
			}
		}
		cur += ovo[sonc[i]];
		len[i][0] = cur;
	}
	suff[sonc[0] + 1][0] = 1;
	len[sonc[0] + 1][1] = 0;
	for(int i = 1; i <= sz[u] - 1; ++i) {
		suff[sonc[0] + 1][i] = 0;
	}
	for(int i = sonc[0], cur = 0; i >= 2; --i) {
		for(int j = 0; j <= sz[u] - 1; ++j) {
			suff[i][j] = 0;
		}
		for(int j = 0; j <= cur; ++j) {
			for(int k = 1; k <= ovo[sonc[i]]; ++k) {
				suff[i][j + k] += suff[i + 1][j] * prob[sonc[i]][k] % mod;
				suff[i][j + k] %= mod;
			}
		}
		cur += ovo[sonc[i]];
		len[i][1] = cur;
		// for(int j = 1; j <= sz[u] - 1; ++j) {
		// 	cout << suff[i][j] << " ";
		// }
	}
	if(sz[u] == 1) {
		prob[u][1] = 1;
		return;
	}
	for(int i = 1; i <= sonc[0]; ++i) {
		int v = sonc[i];
		for(int j = 0; j <= sz[u] - 1; ++j) {
			fin[j] = 0;
		}
		for(int j = 0; j <= len[i - 1][0]; ++j) {
			for(int k = 0; k <= len[i + 1][1]; ++k) {
				fin[j + k] += pref[i - 1][j] * suff[i + 1][k] % mod;
				fin[j + k] %= mod;
			}
		}
		for(int d = 2; d <= n; ++d) {
			int pwp = 0;
			for(int j = 0; j <= sz[u] - 1; ++j) {
				pwp += inv[d + j - 1] * fin[j] % mod;
			}
			// cout << v << " to " << u << " as " << d - 1 << " prob " << prob[v][d - 1] * (d - 1) % mod * pwp % mod << endl;
			pwp %= mod;
			prob[u][d] += prob[v][d - 1] * (d - 1) % mod * pwp % mod;
			prob[u][d] %= mod;
			to_fa[v] += prob[v][d - 1] * (d - 1) % mod * pwp % mod;
		}
		to_fa[v] %= mod;
	}
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios :: sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> c >> t;
	inv[1] = 1;
	for(int i = 2; i <= 5000; ++i) {
		inv[i] = (mod - mod / i) * inv[mod % i] % mod;
	}
	while(t--) {
		ecnt = 0;
		memset(hd, 0, sizeof hd);
		memset(to_fa, 0, sizeof to_fa);
		memset(sz, 0, sizeof sz);
		memset(prob, 0, sizeof prob);
		memset(sonc, 0, sizeof sonc);
		memset(ovo, 0, sizeof ovo);
		cin >> n;
		for(int i = 1, u, v; i <= n - 1; ++i) {
			cin >> u >> v;
			addedge(u, v);
			addedge(v, u);
		}
		dfs(1, 0);
		int ans = 0;
		for(int i = 2; i <= n; ++i) {
			ans += (mod + 1 - to_fa[i]) * sz[i] % mod;
		}
		cout << ans % mod << '\n';
	}
	return 0;
}