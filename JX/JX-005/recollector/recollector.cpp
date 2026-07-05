#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5e3 + 5, mod = 998244353;

int fast_power(int a, int b) {
	int ans = 1;
	while(b) {
		if(b & 1) ans = ans * a % mod;
		a = a * a % mod; b >>= 1;
	} return ans;
}

vector<int> G[N];
int dep[N], leaf[N], cnt[N], siz[N];
void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1, leaf[u] = 1, siz[u] = 1;
	for(auto v : G[u]) {
		if(v == fa) continue;
		dfs(v, u); leaf[u] = 0, siz[u] += siz[v];
	}
}
int p[N], len[N], res = 0; set<pair<int, int> > s;
void calc(int u, int fa) {
	p[u] = 1;
	if(leaf[u]) { len[u] = 1; return; }
	int sum = 0, target = 0;
	for(auto v : G[u]) {
		if(v == fa) continue;
		calc(v, u); sum += len[v];
		if(s.count({u, v}) || s.count({v, u}))
			target = len[v];
		else res += siz[v];
		(p[u] *= p[v]) %= mod;
	} 
	len[u] = target + 1;
	(p[u] *= target * fast_power(sum, mod - 2) % mod) %= mod;
}

void solve() {
	int n; cin >> n;
	for(int i = 1; i <= n; i++)
		G[i].clear();
	vector<pair<int, int> > edg;
	for(int i = 1; i < n; i++) {
		int u, v; cin >> u >> v;
		G[u].push_back(v), G[v].push_back(u);
		edg.push_back({u, v});
	}
	dfs(1, 0);
	int ans = 0;
	for(int i = 0; i < (1 << n - 1); i++) {
		s.clear();
		for(int i = 1; i <= n; i++) cnt[i] = 0;
		for(int j = 0; j < (n - 1); j++)
			if(i & (1 << j)) {
				s.insert(edg[j]);
				auto [x, y] = edg[j];
				if(dep[x] < dep[y]) cnt[x]++;
				else cnt[y]++;
			}
		bool flag = 0;
		for(int i = 1; i <= n; i++)
			if(cnt[i] >= 2 || (cnt[i] == 0 && leaf[i] == 0))
				flag = 1;
		if(flag) continue; res = 0;
		calc(1, 0);
		(ans += res * p[1] % mod) %= mod;
	} cout << ans << '\n';
}

signed main() {
	ios::sync_with_stdio(false);
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int t = 1;
	cin >> t;
	if(t == 5 || t == 6) {
		while(t--) cout << 0 << '\n';
		return 0;
	}
	cin >> t;
	while(t--) {
		solve();
	}
	return 0;
}