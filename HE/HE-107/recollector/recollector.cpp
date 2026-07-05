#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int M = 5000 + 10;
const ll mod = 998244353;
vector < int > G[M];
ll dep[M], n, son[M], fa[M], len[M], maxndep;
ll bec[M], tim, tot, ans;
bool chos[M]; int c, t;

ll qpow(ll x, ll y) {
	ll ans = 1;
	while (y) {
		if (y & 1) ans = x * ans % mod;
		y >>= 1;
		x = x * x % mod;
	}
	return ans;
}

void dfs(int u, int father) {
	dep[u] = dep[father] + 1;
	fa[u] = father; maxndep = max(maxndep, dep[u]);
	for (auto v : G[u]) {
		if (v == fa[u]) continue ;
		dfs(v, u);
	}
}

void dfs1(int u) {
	if (G[u].size() == 1 && G[u][0] == fa[u]) {
		len[u] = 1;
		return ;
	}
	ll sum = 0;
	for (auto v : G[u]) {
		if (v == fa[u]) continue ;
		dfs1(v);
		sum += len[v];
	}
	len[u] = len[son[u]] + 1;
	bec[son[u]] = len[son[u]] * qpow(sum, mod - 2) % mod;
	tim = tim * bec[son[u]] % mod;
}

void collect(int step) {
	if (step > n) {
		tim = 1, tot = 0;
		memset(bec, 0, sizeof(bec));
		memset(len, 0, sizeof(len));
		dfs1(1);
		for (int i = 2; i <= n; i ++) {
			ll sum = dep[i] - 1;
			int anc = i;
			while (anc != 0) {
				sum -= chos[anc];
				anc = fa[anc];
			}
			tot += sum;
		}
		ans = ans + tim * tot % mod;
		ans %= mod;
		return ;
	}
	if (G[step].size() == 1 && G[step][0] == fa[step]) {
		collect(step + 1);
		return ;
	}
	for (auto v : G[step]) {
		if (v == fa[step]) continue ;
		son[step] = v;
		chos[v] = 1;
		collect(step + 1);
		chos[v] = 0;
	}
}

void solve() {
	cin >> n; ans = 0; bool flag = 1;
	for (int i = 1; i < n; i ++) {
		int u, v;
		cin >> u >> v;
		flag &= ((u == i) && (v == i + 1));
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if (n <= 20) {
		dfs(1, 0);
		collect(1);
		cout << ans << "\n";
	} else if (flag) {
		cout << "0\n";
	} 
	for (int i = 1; i <= n; i ++) G[i].clear(), fa[i] = 0, dep[i] = 0, son[i] = 0;
}

int main() {
	
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	cin >> c >> t;
	while (t --) {
		solve();
	}
	
	return 0;
}
