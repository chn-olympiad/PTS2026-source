#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
#define rep(i, a, b) for(int i = (a); i <= (b); i ++)
#define qep(i, a, b) for(int i = (a); i >= (b); i --)
using namespace std;

const int N = 100005;
int C, n, Q, sz[N];
vector <int> g[N];

void add(int u, int v) {
	g[u].pb(v); g[v].pb(u);
}

void dfs(int u, int fa) {
	sz[u] = 1;
	for(int &v : g[u]) {
		if(v == fa) continue;
		dfs(v, u);
		sz[u] += sz[v];
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios :: sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> C >> n;
	rep(i, 1, n - 1) {
		int u, v; cin >> u >> v;
		add(u, v); 
	}
	cin >> Q;
	while(Q --) {
		int a, b, c, d, e; cin >> a >> b >> c >> d >> e;
		rep(i, 1, n) sz[i] = 0;
		dfs(a, 0); int rnk = 1;
		rep(i, 1, n) if(sz[i] > sz[b]) rnk ++;
		if(rnk <= e) cout << "1\n";
		else cout << "0\n";
	} 
	return 0;
}
