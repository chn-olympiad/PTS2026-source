#include<bits/stdc++.h>

using namespace std;
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2
-static
*/
const int N = 2e5 + 10;
int n , m , rt;
vector<int> e[N];
vector<int> tra(int l , int r , int o) {
	vector<int> tmp;
	if(l == r || !o) { tmp.push_back(l); return tmp; }
	tmp.push_back(l); tmp.push_back(r);
	if(l != rt && r != rt) tmp.push_back(rt);
	return tmp;
}
int F(int x , int y) {
//	cerr << x << " " << y << "\n";
	if(x == y) return 1;
	if(x == rt) return 2;
	return (y == rt ? 2 : 3);
}
int dep[N] , lg[N];
int f[N][21];
int lca(int x , int y) {
	if(dep[x] < dep[y]) swap(x , y);
	while(dep[x] != dep[y]) x = f[x][lg[dep[x] - dep[y]]];
	if(x == y) return x;
	for(int i = 20;i >= 0;i --)
		if(f[x][i] != f[y][i]) x = f[x][i] , y = f[y][i];
	return f[x][0];
}
void dfs(int x , int fa) {
	f[x][0] = fa; dep[x] = dep[fa] + 1;
	for(int i = 1;i <= 20;i ++) f[x][i] = f[f[x][i - 1]][i - 1];
	for(auto y : e[x]) if(y != fa) dfs(y , x);
}
int p[N] , d[N];
void dfs2(int x , int fa) {
	p[x] = fa;
	for(auto y : e[x]) if(y != fa) dfs2(y , x);
}
int tot;
int rk[N] , tk[N];
int cmp(int x , int y) {
	int l = 0 , r = 0;
	while(l != e[x].size() && r != e[y].size()) {
//		if(x == 1 && y == 2) {
//			cerr << "cccc" << l << " " << r << " " << e[x][l] << " " << p[x] << "\n";
//			cerr << e[x][l] << " " << e[y][r] << "\n";
//		}
		if(e[x][l] == p[x] && e[y][r] == p[y]) { l ++; r ++; continue ; }
		if(e[x][l] == p[x]) l ++;
		else if(e[y][r] == p[y]) r ++;
		else if(rk[e[x][l]] == rk[e[y][r]]) l ++ , r ++;
		else if(rk[e[x][l]] > rk[e[y][r]]) return 1;
		else return 2;
	}
//	if(x == 1 && y == 2) {
//		cerr << "ccccc" << l << " " << r << "\n";
//		cerr << "qwq\n";
//	}
	if(l != e[x].size()) return 1;
	else if(r != e[y].size()) return 2;
	return 0;
}
bool csp(int x , int y) { return rk[x] > rk[y]; }
void ins(int x) {
//	cerr << x << " ";
	sort(e[x].begin() , e[x].end() , csp);
//	if(x == 1) {
//		for(int i = 1;i <= n;i ++) cerr << rk[i] << ' '; cerr << "\n";
//		cerr << cmp(1 , 2) << "\n";
//	}
	tk[++ tot] = x;
	int k = tot;
	while(k > 1 && cmp(tk[k - 1] , tk[k]) == 1) swap(tk[k] , tk[k - 1]) , k --;
	if(k == 1) rk[x] = 1;
	else if(!cmp(tk[k - 1] , tk[k])) rk[x] = rk[tk[k - 1]];
	else rk[x] = rk[tk[k - 1]] + 1;
	for(int i = k + 1;i <= tot;i ++) {
		if(!cmp(tk[i - 1] , tk[i])) rk[tk[i]] = rk[tk[i - 1]];
		else rk[tk[i]] = rk[tk[i - 1]] + 1;
	}
//	for(int i = 1;i <= tot;i ++) cerr << tk[i] << ' ' << p[tk[i]] << "\n";
//	cerr << "\n";
//	for(int i = 1;i <= tot;i ++) cerr << tk[i] << " " << rk[tk[i]] << " "; cerr << "\n";
}
int g[2010][2010];

signed main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int c; cin >> c;
	cin >> n;
	for(int i = 2;i <= n;i ++) lg[i] = lg[i / 2] + 1;
	for(int i = 1 , u , v;i < n;i ++) {
		cin >> u >> v;
		e[u].push_back(v); e[v].push_back(u);
	}
	cin >> m;
	if(c <= 1) {
		for(int i = 1;i <= n;i ++) if(e[i].size() == n - 1) rt = i;
		int s , t , o1 , o2 , r;
		for(int i = 1;i <= m;i ++) {
			int sm = 0;
			cin >> s >> t >> o1 >> o2 >> r;
			vector<int> t1 = tra(s , t , o1);
			vector<int> t2 = tra(t , s , o1);
			for(auto x : t1)
				for(auto y : t2) sm += (F(x , y) <= r);
			cout << sm << "\n";
		}
		return 0;
	}
	if(c == 2) {
		dfs(1 , 0);
		int s , t , o1 , o2 , r;
		for(int i = 1;i <= m;i ++) {
			int sm = 0;
			cin >> s >> t >> o1 >> o2 >> r;
			cout << i << " ";
			if(!o1 && !o2) cout << (s == t) << "\n";
			else if(o1 && o2) cout << (dep[s] + dep[t] - 2 * dep[lca(s , t)] + 1) << "\n";
			else cout << 1 << "\n";
		}
		return 0;
	}
	for(int i = 1;i <= n;i ++) {
		dfs2(i , 0);
		for(int j = 1;j <= n;j ++)
			d[j] = e[j].size() - 1;
		d[i] ++;
		queue<int> q;
		tot = 0;
		for(int j = 1;j <= n;j ++)
			if(!d[j]) q.push(j);
		while(!q.empty()) {
			int tp = q.front(); q.pop();
			ins(tp); d[p[tp]] --;
			if(!d[p[tp]]) q.push(p[tp]);
		}
		int mx = 0;
		for(int j = 1;j <= n;j ++) mx = max(mx , rk[j]);
		for(int j = 1;j <= n;j ++) g[i][j] = mx - rk[j] + 1;
	}
	int s , t , o1 , o2 , r;
	for(int i = 1;i <= m;i ++) {
		int sm = 0;
		cin >> s >> t >> o1 >> o2 >> r;
		cout << (g[s][t] <= r) << "\n";
	}
	return 0;
}
