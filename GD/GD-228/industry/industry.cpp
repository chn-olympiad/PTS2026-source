#include <bits/stdc++.h>
using namespace std;
constexpr int N = 1e5;
int c;
int n, q;
int d[N + 5];
class graph {
	private:
	int idx;
	public:
	int head[N + 5];
	struct edge {
		int nxt, v;
	} e[(N << 1) + 5];
	constexpr void add_dir(int u, int v) {
		e[++idx] = {head[u], v};
		head[u] = idx;
	}
	constexpr void add_udir(int u, int v) {
		add_dir(u, v), add_dir(v, u); 
	}
} g;
struct node {
	vector<node> a;
	bool operator !=(const node &x) const {
		int sz = min(a.size(), x.a.size());
		for (int i = 0; i < sz; i++)
			if (a[i] != x.a[i]) return true;
		return a.size() != x.a.size();
	}
	bool operator <(const node &x) const {
		int sz = min(a.size(), x.a.size());
		for (int i = 0; i < sz; i++)
			if (a[i] != x.a[i]) return a[i] < x.a[i];
		return a.size() < x.a.size();
	}
} a[N + 5];
void dfs(int u, int fa = 0) {
	a[u].a.clear();
	for (int i = g.head[u]; i; i = g.e[i].nxt) {
		int v = g.e[i].v;
		if (v == fa) continue;
		dfs(v, u);
		a[u].a.emplace_back(a[v]);
	}
	sort(a[u].a.begin(), a[u].a.end());
	reverse(a[u].a.begin(), a[u].a.end());
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	cin >> c >> n;
	for (int _ = 1; _ < n; _++) {
		int u, v;
		cin >> u >> v;
		g.add_udir(u, v), d[u]++, d[v]++;
	}
	int root = 0;
	for (int i = 1; i <= n; i++)
		if (d[i] > 1) root = i;
	cin >> q;
	for (int _ = 1; _ <= q; _++) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (!ox && oy) swap(s, t), swap(ox, oy);
		if (c == 1) {
			vector<int> vt;
			vt.emplace_back(s);
			if (s != t) vt.emplace_back(t);
			if (s != t && s != root && t != root)
				vt.emplace_back(root);
			int ans = 0;
			for (auto i : vt)
				if (i == s || ox)
					for (auto j : vt)
						if (j == t || oy) {
							int res = i == j ? 1 : 1 + (i != root) + (j != root);
							ans += res <= r;
						}
			cout << ans << '\n';
		} else {
			dfs(s);
			node tmp = a[t];
			sort(a + 1, a + n + 1);
			reverse(a + 1, a + n + 1);
			for (int i = 1; i <= n; i++)
				if (!(a[i] != tmp)) {
					cout << (i <= r) << '\n';
					break;
				}
		}
	}
	return 0;
}

