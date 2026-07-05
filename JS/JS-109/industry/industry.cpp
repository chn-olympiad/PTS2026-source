#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> graph[2005], sub[2005];

int fa[2005], cnt[2005];
int a[2005][2005];
pair<int, int> b[2005];

void dfs(int u, int fa = 0) {
	int x = fa;
	while (x) {
		sub[x].push_back(u);
		x = ::fa[x];
	}
	::fa[u] = fa;
	for (int v : graph[u]) {
		if (v != fa) {
			dfs(v, u);
			cnt[u]++;
		}
	}
}

struct node {
	int id;
	vector<int> ch;
};

bool operator >(node a, node b) {
	for (int i = 0; i < min(a.ch.size(), b.ch.size()); i++) {
		if (a.ch[i] != b.ch[i]) {
			return a.ch[i] > b.ch[i];
		}
	}
	return a.ch.size() > b.ch.size();
}

priority_queue<node, vector<node>, greater<node> > que;

void build(int rt) {
	for (int i = 1; i <= n; i++) {
		sub[i].clear();
	}
	memset(fa, 0, sizeof fa);
	memset(cnt, 0, sizeof cnt);
	dfs(rt);
	int now = 1;
	for (int i = 1; i <= n; i++) {
		if (cnt[i] == 0) {
			node x;
			x.id = i;
			que.push(x);
		}
	}
	node lst = node();
	while (que.size()) {
		node x = que.top();
		que.pop();
		cnt[fa[x.id]]--;
		if (x > lst || lst > x) {
			a[rt][x.id] = ++now;
		} else {
			a[rt][x.id] = now;
		}
		if (!cnt[fa[x.id]]) {
			node y;
			y.id = fa[x.id];
			for (int v : sub[fa[x.id]]) {
				y.ch.push_back(a[rt][v]);
			}
			sort(y.ch.begin(), y.ch.end());
			que.push(y);
		}
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int C;
	scanf("%d %d", &C, &n);
	for (int i = 0; i < n - 1; i++) {
		int u, v;
		scanf("%d %d", &u, &v);
		graph[u].push_back(v);
		graph[v].push_back(u);
	}
	for (int rt = 1; rt <= n; rt++) {
		build(rt);
		for (int j = 1; j <= n; j++) {
			b[j] = make_pair(a[rt][j], j);
		}
		sort(b + 1, b + 1 + n);
		reverse(b + 1, b + 1 + n);
		b[0].first = -1;
		for (int i = 1; i <= n; i++) {
			if (b[i].first == b[i - 1].first) {
				a[rt][b[i].second] = a[rt][b[i - 1].second];
			} else {
				a[rt][b[i].second] = i;
			}
		}
	}
	int q;
	scanf("%d", &q);
	while (q--) {
		int u, v, oa, ob, r;
		scanf("%d %d %d %d %d", &u, &v, &oa, &ob, &r);
		printf("%d\n", (a[u][v] <= r));
	}
}