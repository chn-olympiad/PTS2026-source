#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

struct Edge {
	int to, next;
};

int c, n, m;
int fa[25][MAXN];
int dep[MAXN];

int cnt;
int head[MAXN];
Edge e[MAXN * 2];

void DFS(int u) {
	//cout << u << endl;
	for (int i = head[u]; i; i = e[i].next) {
		int v = e[i].to;
		if (v == fa[0][u]) continue;
		
		fa[0][v] = u;
		dep[v] = dep[u] + 1;
		DFS(v);
	}
}

void Init() {
	for (int j = 1; j <= 20; ++j)
	for (int i = 1; i <= n; ++i) fa[j][i] = fa[j - 1][ fa[j - 1][i] ];
}

int Query(int x, int y) {
	if (x == y) return 1;
	int sum = dep[x] + dep[y];
	//cout << x << " " << y << endl;
	if (dep[x] < dep[y]) swap(x, y);
	for (int i = 20; i >= 0; --i)
		if ( dep[ fa[i][x] ] > dep[y] ) x = fa[i][x];
		
	if (dep[x] != dep[y] ) x = fa[0][x];
	//cout << x << " " << y << endl;
	if (x == y) return sum - 2 * dep[x] + 1;
	for (int i = 20; i >= 0; --i) 
		if (fa[i][x] != fa[i][y]) x = fa[i][x], y = fa[i][y];
		//cout << x << " " << y << endl;
	if (x != y) x = fa[0][x];
	//cout << x << endl;
	return sum - 2 * dep[x] + 1;
}

void Add_Edge(int x, int y) {
	e[++cnt] = (Edge) {y, head[x]};
	head[x] = cnt;
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	cin >> c >> n;
	for (int i = 1; i < n; ++i) {
		int x, y;
		scanf("%d %d", &x, &y);
		Add_Edge(x, y);
		Add_Edge(y, x);
	}
	
	DFS(1);
	Init();
	
	cin >> m;
	for (int i = 1; i <= m; ++i) {
		int x, y, op1, op2, r;
		scanf("%d %d %d %d %d", &x, &y, &op1, &op2, &r);
		if (op1 == 0 || op2 == 0) printf("%d\n", 1);
		else {
			int ans = Query(x, y);
			printf("%d\n", ans);
		}
	}
}
