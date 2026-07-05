#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
struct node{
	int to, nxt;
}edge[N << 1];
int c, n, head[N], tot, m, f[N][21], dis[N];
void add(int u, int v) {
	edge[++ tot] = {v, head[u]};
	head[u] = tot;
}
void solve1(int x, int y, int ox, int oy, int r) {
	if(x == y) {
		cout << 1;
		cout << '\n';
		return;
	}
	int cnt = 0;
	for(int i = head[x]; i; i = edge[i].nxt) {
		cnt ++;
		if(cnt > 1) break;
	}
	if(cnt == 1) {
		if(ox == 0 && oy == 0) {
			if(y == edge[head[x]].to) {
				if(r >= 2) cout << 1;
				else cout << 0;
			}else {
				if(r >= 3) cout << 1;
				else cout << 0;
			}
		}else if(ox == 0 && oy == 1) {
			if(y == edge[head[x]].to) {
				if(r >= 2) cout << 2;
				else cout << 1;
			}else {
				if(r >= 3) cout << 3;
				else if(r >= 2) cout << 2;
				else cout << 1;
			}
		}else if(ox == 1 && oy == 0) {
			if(y == edge[head[x]].to) {
				if(r >= 2) cout << 2;
				else cout << 1;
			}else {
				if(r >= 3) cout << 3;
				else if(r >= 2) cout << 2;
				else cout << 1;
			}
		}else {
			if(y == edge[head[x]].to) {
				if(r >= 2) cout << 4;
				else cout << 2;
			}else {
				if(r >= 3) cout << 9;
				else if(r >= 2) cout << 7;
				else cout << 3;
			}
		}
	}else {
		if(ox == 0 && oy == 0) {
			if(r >= 2) cout << 1;
			else cout << 0;
		}else if(ox == 0 && oy == 1) {
			if(r >= 2) cout << 2;
			else cout << 1;
		}else if(ox == 1 && oy == 0) {
			if(r >= 2) cout << 2;
			else cout << 1;
		}else {
			if(r >= 2) cout << 4;
			else cout << 2;
		}
	}
	cout << '\n';
}
void dfs(int u, int fa) {
	f[u][0] = fa;
	for(int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if(v == fa || dis[v]) continue;
		dis[v] = dis[u] + 1;
		dfs(v, u);
	}
}
int LCA(int x, int y) {
	if(dis[x] < dis[y]) swap(x, y);
	for(int i = 20; i >= 0; i --) {
		if(dis[f[x][i]] >= dis[y]) {
			x = f[x][i];
			if(dis[x] == dis[y]) break;
		}
	}
	if(x == y) return x;
	for(int i = 20; i >= 0; i --) {
		if(f[x][i] != f[y][i]) {
			x = f[x][i], y = f[y][i];
		}
	}
	return f[x][0];
}
void solve2(int x, int y, int ox, int oy, int r) {
	if(x == y) {
		cout << 1 << '\n';
		return;
	}
	if((ox ^ oy) == 1) {
		cout << 1;
	}else {
		if(ox == 0) {
			cout << 0;		
		}else {
			int len = dis[x] + dis[y] - 2 * dis[LCA(x, y)] + 1;
			cout << len;
		}
	}
	cout << '\n';
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);cout.tie(NULL);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c;
	cin >> n;
	for(int i = 1; i < n; i ++) {
		int u, v;
		cin >> u >> v;
		add(u, v);
		add(v, u);
	}
	dis[1] = 1;
	dfs(1, 0);
	for(int j = 1; j <= 20; j ++) {
		for(int i = 1; i <= n; i ++) {
			f[i][j] = f[f[i][j - 1]][j - 1];
		}
	}
	cin >> m;
	for(int i = 1; i <= m; i ++) {
		int x, y, ox, oy, r;
		cin >> x >> y >> ox >> oy >> r;
		if(c <= 1) {
			solve1(x, y, ox, oy, r);
		}else if(c == 2) {
			solve2(x, y, ox, oy, r);	
		}
	}
	return 0;
}
 
