#include <bits/stdc++.h>
using namespace std;
const int N = 1e5, L = 18;
int cas, n, m;
vector <int> gra[N + 10];
namespace getl {
	int mind[N + 10][L + 3];
	int dfn[N + 10], C = 0, fat[N + 10], dep[N + 10];
	void dfs(int u, int fa) {
		dfn[u] = ++C;
		fat[u] = fa;
		dep[u] = dep[fa] + 1;
		mind[C][0] = u;
		for(int i = 0; i < gra[u].size(); i++) {
			int v = gra[u][i];
			if(v == fa) continue;
			dfs(v, u);
		}
	}
	void prep() {
		dfs(1, 0);
		for(int j = 1; j <= L; j++)
			for(int i = 1; i + (1 << j) - 1 <= n; i++)
				if(dep[mind[i][j - 1]] < dep[mind[i + (1 << (j - 1))][j - 1]])
					mind[i][j] = mind[i][j - 1];
				else mind[i][j] = mind[i + (1 << (j - 1))][j - 1];
	}
}
int getlca(int u, int v) {
	using namespace getl;
	if(u == v) return u;
	if(dfn[u] > dfn[v]) swap(u, v);
	int L = __lg(dfn[v] - dfn[u]);
	if(dep[mind[dfn[u] + 1][L]] < dep[mind[dfn[v] - (1 << L) + 1][L]])
		return fat[mind[dfn[u] + 1][L]];
	else return fat[mind[dfn[v] - (1 << L) + 1][L]];
}
vector <int> path(int u, int v) {
	int w = getlca(u, v);
	int now = u;
	vector <int> tmp;
	while(now != w) {
		tmp.push_back(now);
		now = getl::fat[now];
		if(now == w) break;
	}
	now = v;
	while(now != w) {
		tmp.push_back(now);
		now = getl::fat[now];
		if(now == w) break;
	}
	tmp.push_back(w);
	return tmp;
}
int dist(int u, int v) {
	using namespace getl;
	return dep[u] + dep[v] - 2 * dep[getlca(u, v)] + 1;
}

namespace sub1 {
	int rt = 0;
	void solve() {
		for(int i = 1; i <= n; i++)
			if(gra[i].size() > 1) rt = i;
		cin >> m;
		for(int i = 1; i <= m; i++) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			vector <int> vecs, vect;
			if(!ox) vecs.push_back(s);
			else vecs = path(s, t);
			if(!oy) vect.push_back(t);
			else vect = path(s, t);

			int ans = 0;
			for(int j = 0; j < vecs.size(); j++) {
				for(int k = 0; k < vect.size(); k++) {
					int ss = vecs[j], tt = vect[k], f = 0;
					if(ss == rt) {
						if(tt == rt) f = 1;
						else f = 2;
					}
					else {
						if(tt == ss) f = 1;
						else if(tt == rt) f = 2;
						else f = 3;
					}
					if(f <= r) ans++;
				}
			}
			cout << ans << '\n';
		}
	}
}
namespace sub2 {
	void solve() {
		cin >> m;
		for(int i = 1; i <= m; i++) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if(!ox && !oy) cout << (s == t) << '\n';
			else if(!ox && oy) cout << 1 << '\n';
			else if(ox && !oy) cout << 1 << '\n';
			else cout << dist(s, t) << '\n';
		}
	}
}
namespace sub3t4 {
	void solve() {
		cin >> m;
		for(int i = 1; i <= m; i++) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			vector <int> vecs, vect;
			if(!ox) vecs.push_back(s);
			else vecs = path(s, t);
			if(!oy) vect.push_back(t);
			else vect = path(s, t);

			int ans = 0;
			for(int j = 0; j < vecs.size(); j++)
			for(int t = 0; t < vect.size(); t++) {
				int a = vecs[j], b = vect[t];
				if(dist(a, b) <= 2) ans++;
			}
			cout << ans << '\n';
		}
	}
}
namespace sub5t8 {
	const int N = 2000;
	vector <int> vs[N + 10];
	int ord[N + 10];
	bool cmp(int &x, int &y) {
		int equal = 1;
		for(int i = 0; i < min((int)vs[x].size(), (int)vs[y].size()); i++)
			if(vs[x][i] != vs[y][i]) return vs[x][i] > vs[y][i];
		return (int)vs[x].size() > (int)vs[y].size();
	}
	void dfs(int u, int fa) {
		int child = 0;
		for(int i = 0; i < gra[u].size(); i++) {
			int v = gra[u][i];
			if(v == fa) continue;
			dfs(v, u);
			child++;
		}
		if(child == 0) {
			vs[u].push_back(0);
			return ;
		}
		else {
			for(int i = 0; i < gra[u].size(); i++) {
				int v = gra[u][i];
				if(v == fa) continue;
				for(int j = 0; j < vs[v].size(); j++)
					vs[u].push_back(vs[v][j] + 1);
			}
		}
	}
	int f[N + 10][N + 10];
	void calc(int u) {
		for(int i = 1; i <= n; i++) {
			for(int j = 1; j <= n; j++) vs[j].clear();
			dfs(i, 0);
			for(int j = 1; j <= n; j++) 
				sort(vs[j].begin(), vs[j].end()),
				reverse(vs[j].begin(), vs[j].end()),
				ord[j] = j;
			sort(ord + 1, ord + n + 1, cmp);

			int k = 1;
			for(int j = 1; j <= n; j++) {
				while(k <= n && cmp(ord[k], ord[j])) k++;
				f[i][ord[j]] = k;
			}
		}
	}
	void solve() {
		for(int u = 1; u <= n; u++) 
			calc(u);
		cin >> m;
		for(int i = 1; i <= m; i++) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			vector <int> vecs, vect;
			if(!ox) vecs.push_back(s);
			else vecs = path(s, t);
			if(!oy) vect.push_back(t);
			else vect = path(s, t);

			int ans = 0;
			for(int j = 0; j < vecs.size(); j++) {
				for(int k = 0; k < vect.size(); k++) {
					int u = vecs[j], v = vect[k];
					if(f[u][v] <= r) ans++;
				}
			}
			cout << ans << '\n';
		}
	}
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> cas >> n;
	for(int i = 1, x, y; i < n; i++) {
		cin >> x >> y;
		gra[x].push_back(y);
		gra[y].push_back(x);
	}
	getl::prep();
	if(cas == 1) sub1::solve();
	else if(cas == 2) sub2::solve();
	else if(cas >= 3 && cas <= 4) sub3t4::solve();
	else if(cas >= 5 && cas <= 8) sub5t8::solve();
}
//The last 24min
//Away From OI, forever
//CatFromMars or SIXIANG32
//Goodbye everybody, I've got to go
//Gotta leave you all behind and face the truth