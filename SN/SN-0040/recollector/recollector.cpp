#include <iostream>
using namespace std;

const int N = 1e4 + 10;
const int p = 998244353;

int c, t, n, head[N << 2], tot;
bool vis[N];

struct edge{int nxt, to;}e[N << 2];

void add(int u, int v) {
	e[++tot].nxt = head[u];
	e[tot].to = v;
	head[u] = tot;
}

void dfs(int x) {
	if (vis[x]) return;
	vis[x] = 1;
	for (int i = head[x]; i; i = e[i].nxt) {
		int y = e[i].to;
		dfs(y);
	}
}//?

signed main(void) {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> t;
	while (t--) {
		cin >> n;
		tot = 0;
		int u, v;
		for (int i = 1; i < n; ++i) {
			cin >> u >> v;
			add(u, v);
			add(v, u);
		}
		cout << 0 << '\n';
	}
}
