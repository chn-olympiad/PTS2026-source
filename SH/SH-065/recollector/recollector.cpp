#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll mod = 998244353;
const int N = 5005;
ll c, T, n, m, ans;
ll id[N], hvson[N], len[N], sum[N], d[N], f[N], siz[N]; 
vector<int> G[N];
ll qpow(ll a, ll b) {
	ll res = 1;
	while (b) {
		if (b & 1ll) res = res * a % mod;
		a = a * a % mod; b >>= 1ll;
	}
	return res % mod;
}
void dfsinit(int u, int fa) {
	f[u] = fa;
	d[u] = d[fa] + 1;
	siz[u] = 1;
	for (auto v: G[u]) {
		if (v == fa) continue;
		dfsinit(v, u);
		siz[u] += siz[v];
	}
}
bool cmpd(int x, int y) {
	return d[x] > d[y];
}
ll sump = 0;
void dfshvson(int dep) {
	if (dep > m) {
		for (int i = 1; i <= n; i ++)
			if (G[i].size() > 1 || i == 1) len[i] = 0, sum[i] = 0;
		for (int i = 1; i <= n; i ++)
			if (G[i].size() == 1) len[i] = 1, sum[f[i]] ++;
		ll p = 1;
		for (int i = 1; i <= m; i ++) {
			len[id[i]] = len[hvson[id[i]]] + 1;
			p = p * len[hvson[id[i]]] % mod;
			p = p * qpow(sum[id[i]], mod - 2) % mod;
			sum[f[id[i]]] += len[id[i]];
		}
		sump += p;
		for (int i = 2; i <= n; i ++)
			if (i != hvson[f[i]])
				ans = (ans + p * siz[i] % mod) % mod;
		return;
	}
	for (auto v: G[id[dep]]) {
		if (v == f[id[dep]]) continue;
		hvson[id[dep]] = v;
		dfshvson(dep + 1);
	}
}
void solve() {
	scanf("%lld", &n);
	m = 0;
	for (int i = 1; i <= n; i ++) {
		G[i].clear();
		len[i] = 0; sum[i] = 0; hvson[i] = 0; id[i] = 0;
		d[i] = 0; siz[i] = 0; f[i] = 0;
	}
	bool subA = 1;
	for (int i = 1; i < n; i ++) {
		int u, v; scanf("%d %d", &u, &v);
		if (v != u + 1) subA = 0;
		G[u].push_back(v); G[v].push_back(u);
	}
	if (subA) {
		printf("0\n");
		return;
	}
	dfsinit(1, 0);
	for (int i = 1; i <= n; i ++) {
		if (G[i].size() > 1 || i == 1) id[++m] = i;
	}
	hvson[0] = 1;
	sort(id + 1, id + m + 1, cmpd);
	ans = 0;
	dfshvson(1);
	printf("%lld\n", ans);
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%lld %lld", &c, &T);
	while (T--) solve();
	return 0;
}
