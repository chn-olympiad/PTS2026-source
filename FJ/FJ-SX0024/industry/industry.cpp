#include <bits/stdc++.h>
typedef long long ll;
using namespace std;
const int N = 1e5 + 7, LOGN = 17;

struct Graph {
	vector<int> e[N];

	inline void insert(int u, int v) {
		e[u].emplace_back(v);
	}
} G;

int fa[N][LOGN], dep[N], LOG[N];

int testid, n, m;

void dfs(int u, int f) {
	fa[u][0] = f, dep[u] = dep[f] + 1;

	for (int i = 1; i < LOGN; ++i)
		fa[u][i] = fa[fa[u][i - 1]][i - 1];

	for (int v : G.e[u])
		if (v != f)
			dfs(v, u);
}

inline int jump(int x, int k) {
	while (k)
		x = fa[x][LOG[k & -k]], k ^= k & -k;

	return x;
}

inline int LCA(int x, int y) {
	if (dep[x] < dep[y])
		swap(x, y);

	x = jump(x, dep[x] - dep[y]);

	if (x == y)
		return x;

	for (int i = LOG[n]; ~i; --i)
		if (fa[x][i] != fa[y][i])
			x = fa[x][i], y = fa[y][i];

	return fa[x][0];
}

inline int dist(int x, int y) {
	return dep[x] + dep[y] - dep[LCA(x, y)] * 2 + 1;
}

inline bool located(int x, int y, int z) {
	int w = LCA(x, y);
	return dep[z] >= dep[w] && ((dep[z] <= dep[x] && jump(x, dep[x] - dep[z]) == z) ||
				(dep[z] <= dep[y] && jump(y, dep[y] - dep[z]) == z));
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d%d", &testid, &n);

	for (int i = 1; i < n; ++i) {
		int u, v;
		scanf("%d%d", &u, &v);
		G.insert(u, v), G.insert(v, u);
	}

	LOG[0] = -1;

	for (int i = 1; i <= n; ++i)
		LOG[i] = LOG[i >> 1] + 1;

	dfs(1, 0);
	scanf("%d", &m);
	int rt = 0;

	for (int i = 1; i <= n; ++i)
		if (G.e[i].size() == n - 1)
			rt = i;

	while (m--) {
		int s, t, x, y, r;
		scanf("%d%d%d%d%d", &s, &t, &x, &y, &r);

		if (testid == 1) {
			if (x && y) {
				vector<ll> cnt(4);
				int d = dist(s, t);
				bool flag = located(s, t, rt);
				cnt[1] = d;
				cnt[2] = (flag ? d + (d - 1) * 2 : d);
				cnt[3] = 1ll * d * d;
				printf("%lld\n", cnt[min(r, 3)]);
			} else if (x || y) {
				if (!y)
					swap(s, t);

				vector<int> cnt(4);
				int d = dist(s, t);
				cnt[1] = 1;
				cnt[2] = (s == rt ? d : (located(s, t, rt) ? 2 : 1));
				cnt[3] = d;
				printf("%d\n", cnt[min(r, 3)]);
			} else {
				int res = (s == t ? 1 : (s == rt || t == rt ? 2 : 3));
				puts(res <= r ? "1" : "0");
			}
		} else if (testid == 2)
			printf("%d\n", x && y ? dist(s, t) : (x || y ? 1 : s == t));
		else
			puts("?");
	}

	return 0;
}