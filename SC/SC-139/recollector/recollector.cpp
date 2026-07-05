#include <bits/stdc++.h>
#define int long long
#define MOD 998244353
using namespace std;
const int N = 5010;
int ID, t, n, m;
struct Edge {
	int u, v;
} eg[N];

namespace Brute {
	int pos, val, seq[N], son[N], l[N], p[N], res[N];
	vector <int> g[N];
	int qpow(int a, int b) {
		int res = 1;
		while (b) {
			if (b & 1) res = res * a % MOD;
			a = a * a % MOD;
			b >>= 1;
		}
		return res;
	}
	void get() {
		queue <pair <int, int> > que;
		que.push({ 1, 0 });
		while (que.size()) {
			int u = que.front().first, fa = que.front().second;
			que.pop();
			seq[++pos] = u;
			auto it = find(g[u].begin(), g[u].end(), fa);
			if (it != g[u].end()) g[u].erase(it);
			for (int v : g[u])
				que.push({ v, u });
		}
	}
	void calc(int u, int cnt) {
		res[u] = (res[u] + cnt * val % MOD) % MOD;
		if (son[u]) calc(son[u], cnt);
		for (int v : g[u]) {
			if (v == son[u]) continue;
			calc(v, cnt + 1);
		}
	}
	void dfs(int pos) {
		if (pos == 0) {
			val = 1;
			for (int i = 1; i <= n; ++i)
				val = val * p[i] % MOD;
			calc(1, 0);
			return ;
		}
		int sum = 0, u = seq[pos];
		for (int v : g[u]) sum = (sum + l[v]) % MOD;
		int down = qpow(sum, MOD - 2);
		for (int v : g[u]) {
			son[u] = v;
			l[u] = l[v] + 1;
			p[u] = l[v] * down % MOD;
			dfs(pos - 1);
			son[u] = 0;
			l[u] = 0;
			p[u] = 0;
		}
		if (g[u].size() == 0) {
			p[u] = 1;
			l[u] = 1;
			dfs(pos - 1);
			p[u] = 0;
			l[u] = 0;
		}
	}
	void solve() {
		pos = 0;
		for (int i = 1; i <= n; ++i) {
			g[i].clear();
			res[i] = 0;
		}
		for (int i = 1; i < n; ++i) {
			g[eg[i].u].push_back(eg[i].v);
			g[eg[i].v].push_back(eg[i].u);
		}
		get();
		dfs(n);
		int sum = 0;
		for (int i = 1; i <= n; ++i)
			sum = (sum + res[i]) % MOD;
		printf("%lld\n", sum);
	}
}

namespace A {
	bool judge() {
		for (int i = 1; i < n; ++i)
			if (eg[i].u != i || eg[i].v != i + 1)
				return 0;
		return 1;
	}
	void solve() {
		puts("0");
	}
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> ID >> t;
	while (t--) {
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			eg[i] = { u, v };
		}
		if (A::judge()) A::solve();
		else Brute::solve();
	}
	fclose(stdin), fclose(stdout);
	return 0;
}