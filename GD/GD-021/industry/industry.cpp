#include <bits/stdc++.h>
using namespace std;
const int maxn = 2e5 + 5;
int n, c;
vector<int> e[maxn];
int mat[2005][2005];
struct node {
	int x, y; 
};
vector<node> opt;
vector<int> sz[maxn];
bool cmp(int x, int y);
bool chk(int x, int y) {
	return !cmp(x, y) && !cmp(y, x);
}
bool cmp(int x, int y) {
	if(mat[x][y] != -1)
		return mat[x][y];
//	cout << x << " " << y << endl;
	opt.push_back(node{x, y});
	for (int i = 0; i < min(sz[x].size(), sz[y].size()); i++)
		if(!chk(sz[x][i], sz[y][i]))
			return mat[x][y] = cmp(sz[x][i], sz[y][i]);
	if(sz[x].size() > sz[y].size())
		return mat[x][y] = 1;
	return mat[x][y] = 0;
}
void dfs(int u, int fa) {
	sz[u].clear(); 
	for (int i = 0; i < e[u].size(); i++) {
		int v = e[u][i];
		if(v == fa)
			continue;
		dfs(v, u);
		sz[u].push_back(v);
		for (int j = 0; j < sz[v].size(); j++)
			sz[u].push_back(sz[v][j]);
	}
	sort(sz[u].begin(), sz[u].end(), cmp);
//	cout << u << endl;
}
int rk[2005][2005], q;
int dep[maxn], f[maxn][21];
void srh(int u, int fa) {
	f[u][0] = fa, dep[u] = dep[fa] + 1;
	for (int i = 0; i < e[u].size(); i++) {
		int v = e[u][i];
		if(v == fa)
			continue;
		srh(v, u);
	}
}
void prepare() {
	for (int j = 1; j <= 20; j++)
		for (int i = 1; i <= n; i++)
			f[i][j] = f[f[i][j - 1]][j - 1];
}
int lca(int x, int y) {
	if(dep[x] < dep[y])
		swap(x, y);
	int ans = dep[x] + dep[y];
	for (int i = 20; i >= 0; i--)
		if(dep[f[x][i]] >= dep[y])
			x = f[x][i];
	for (int i = 20; i >= 0; i--)
		if(f[x][i] != f[y][i])
			x = f[x][i], y = f[y][i];
	return (x != y ? ans - 2 * dep[f[x][0]] : ans - 2 * dep[x]) + 1;
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for (int i = 1; i < n; i++) {
		int x, y; cin >> x >> y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	memset(mat, -1, sizeof(mat));
	if(c >= 5 && c <= 8) {
		for (int i = 1; i <= n; i++) {
			dfs(i, 0);
		//	cerr << i << endl;
			int lst = 0;
			for (int j = 0; j < n - 1; j++) {
				if(j == 0 || !chk(sz[i][j - 1], sz[i][j]))
					rk[i][sz[i][j]] = j + 2, lst = j + 1;
				else
					rk[i][sz[i][j]] = lst + 1;
			//	cout << i << " " << sz[i][j] << " " << chk(sz[i][0], sz[i][1]) << endl;
			}
		//	cout << i << endl;
			rk[i][i] = 1;
		//	cout << rk[2][3] << " " << rk[2][1] << " " << chk(3, 1) << endl;
//			for (int i = 1; i <= n; i++)
//				for (int j = 1; j <= n; j++)
//					cout << mat[i][j] << (j == n ? '\n' : ' ');
//			cout << endl;
			for (int j = 0; j < opt.size(); j++)
				mat[opt[j].x][opt[j].y] = -1;
			opt.clear();
		}
		cin >> q;
		while(q--) {
			int st, ed, x, y, r;
			cin >> st >> ed >> x >> y >> r;
			cout << (rk[st][ed] <= r) << endl;
		}
		return 0;
	}
	if(c == 2) {
		srh(1, 0);
		prepare();
		cin >> q;
		while(q--) {
			int st, ed, x, y, r;
			cin >> st >> ed >> x >> y >> r;
			if(x + y == 1)
				cout << 1 << endl;
			if(x + y == 0)
				cout << (st == ed) << endl;
			if(x + y == 2)
				cout << lca(st, ed) << endl;
		}
	}
	return 0;
}
