#include <bits/stdc++.h>
using namespace std;

const int N = 100010, base = 131, mod1 = 1e9 + 7, mod2 = 1e9 + 9;
int tid, n, T;
vector<int> e[N];

namespace solve1{
	const int M = 2020;
	int f[M][M];
	int *rk;
	int fa[M], son[M];
	struct node{
		vector<int> seq, h1, h2;
		void add(int x) {
			seq.push_back(x);
		}
		void init() {
			reverse(seq.begin(), seq.end());
			h1.resize(seq.size()), h2.resize(seq.size());
			for (int i=0; i<seq.size(); ++i) {
				h1[i] = h2[i] = seq[i];
				if (i) h1[i] = (h1[i] + 1ll * base * h1[i - 1]) % mod1, h2[i] = (h2[i] + 1ll * base * h2[i - 1]) % mod2;
			}
		}
		bool operator == (const node &y) const {
			int len = seq.size();
			if (y.seq.size() != len) return false;
			if (!len) return true;
			--len;
			return h1[len] == y.h1[len] && h2[len] == y.h2[len];
		}
		bool operator > (const node &y) const { // rev >
			int l = 0, r = min(seq.size(), y.seq.size()) - 1, ret = -1;
			while (l <= r) {
				int mid = (l + r) >> 1;
				if (h1[mid] == y.h1[mid] && h2[mid] == y.h2[mid]) ret = mid, l = mid + 1;
				else r = mid - 1;
			}
			int n1 = ret + 1 == seq.size() ? -1 : seq[ret + 1], n2 = ret + 1 == y.seq.size() ? -1 : y.seq[ret + 1];
			return n1 > n2;
		}
	}a[M];
	struct qu{
		int id;
		bool operator < (const qu &y) const {
			return a[id] > a[y.id];
		}
	};
	void dfs(int x) {
		son[x] = 0;
		for (auto y : e[x]) if (y != fa[x])
			fa[y] = x, ++son[x], dfs(y);
	}
	int to[N], s[N];
	void work(int rt) {
		fa[rt] = 0, dfs(rt);
		priority_queue<qu> q;
		for (int i=1; i<=n; ++i) {
			while (!a[i].seq.empty()) a[i].seq.pop_back();
			if (!son[i]) q.push((qu) {i});
		}
		int cnt = 0, num = 0, lst = 0;
		while (!q.empty()) {
			int x = q.top().id; q.pop();
			// printf("x %d: ", x);
			// for (auto i : a[x].seq) printf("%d ", i); putchar(10);
			++num;
			if (lst && a[x] == a[lst]) rk[x] = cnt;
			else rk[x] = cnt = num;
			lst = x;
			if (!fa[x]) continue;
			a[fa[x]].add(rk[x]);
			if (--son[fa[x]] == 0) a[fa[x]].init(), q.push((qu) {fa[x]})/*, printf("push %d\n", fa[x])*/;
		}
		for (int i=1; i<=n; ++i) s[i] = rk[i];
		sort(s + 1, s + n + 1);
		for (int i=n,j; i; i=j) {
			j = i - 1;
			while (s[j] == s[i]) --j;
			to[s[i]] = n - i + 1;
		}
		for (int i=1; i<=n; ++i) rk[i] = to[rk[i]];
		// printf("rt %d: ", rt);
		// for (int i=1; i<=n; ++i) printf("%d ", rk[i]);
		// putchar(10);
	}
	void solve() {
		for (int i=1; i<=n; ++i) {
			rk = f[i], work(i);
		}
		cin >> T;
		while (T--) {
			int u, v, ox, oy, lim; cin >> u >> v >> ox >> oy >> lim;
			cout << (f[u][v] <= lim) << "\n";
		}
	}
}

namespace flower{
	int rt;
	vector<int> path(int u, int v) {
		if (u == v) return {u};
		else if (u == rt || v == rt) return {u, v};
		else return {u, rt, v};
	}
	int f(int x, int y) {
		if (x == rt) return y == rt ? 1 : 2;
		return y == x ? 1 : (y == rt ? 2 : 3);
	}
	void solve() {
		for (int i=1; i<=n; ++i) if (e[i].size() == n - 1) rt = i;
		cin >> T;
		while (T--) {
			int u, v, ox, oy, lim; cin >> u >> v >> ox >> oy >> lim;
			vector<int> x, y;
			if (ox) x = path(u, v);
			else x = {u};
			if (oy) y = path(u, v);
			else y = {v};
			int ret = 0;
			for (auto i : x) for (auto j : y) ret += f(i, j) <= lim;
			cout << ret << "\n";
		}
	}
}

namespace sub2{
	int f[N][18], dep[N];
	void dfs(int x) {
		for (auto y : e[x]) if (!dep[y]) {
			dep[y] = dep[x] + 1, f[y][0] = x;
			for (int i=1; i<=17; ++i)
				f[y][i] = f[f[y][i - 1]][i - 1];
			dfs(y);
		}
	}
	int get_lca(int x, int y) {
		if (dep[x] < dep[y]) swap(x, y);
		for (int i=17; ~i; --i) if (dep[f[x][i]] >= dep[y]) x = f[x][i];
		if (x == y) return x;
		for (int i=17; ~i; --i) if (f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
		return f[x][0];
	}
	int get_dis(int x, int y) {
		return dep[x] + dep[y] - 2 * dep[get_lca(x, y)];
	}
	void solve() {
		dep[1] = 1, dfs(1);
		cin >> T;
		while (T--) {
			int u, v, ox, oy, lim; cin >> u >> v >> ox >> oy >> lim;
			if (ox + oy == 1) cout << "1\n";
			else if (!ox && !oy) cout << (u == v) << "\n";
			else cout << get_dis(u, v) + 1 << "\n";
		}
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios :: sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> tid >> n;
	for (int i=1; i<n; ++i) {
		int u, v; cin >> u >> v;
		e[u].push_back(v), e[v].push_back(u);
	}
	if (tid <= 1) {
		flower :: solve(); return 0;
	}
	if (tid <= 2) {
		sub2 :: solve(); return 0;
	}
	if (tid <= 8) {
		solve1 :: solve(); return 0;
	}
	return 0;
}