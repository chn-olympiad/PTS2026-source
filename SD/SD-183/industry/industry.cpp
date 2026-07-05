#include <bits/stdc++.h>

#define int long long

using namespace std;

const int N = 1e5 + 5;

struct node {
	vector <node> v;
	int size() {
		return v.size();
	}
};

int c, n, m, f[2005][2005], st[N][21], x;

vector <int> g[N];

node a[N], O;

bool cmp (node a, node b) {
	if (b.v.size() == 0) return a.size() > 0;
	if (a.v.size() == 0) return false;
	for (int i = 0; i < (int)min(a.size(), b.size()); ++ i ) {
		if (cmp(a.v[i], b.v[i]) || cmp(b.v[i], a.v[i])) {
			if (cmp(a.v[i], b.v[i])) return true;
			return false;
		}
	}
	return a.size() > b.size();
}

int dfn[N], id[N], siz[N], idx;

void dfs (int u, int fa) {
	dfn[u] = ++ idx;
	id[idx] = u;
	siz[u] = 1;
	for (int v : g[u]) {
		if (v == fa) continue;
		dfs(v, u);
		siz[u] += siz[v];
	//	a[u].v.push_back(a[v]);
	}
	for (int i = dfn[u] + 1; i <= dfn[u] + siz[u] - 1; ++ i ) a[u].v.push_back(a[id[i]]);// cout << u << ' ' << id[i] << endl; 
	sort(a[u].v.begin(), a[u].v.end(), cmp);
	return;
}

node b[N];

int dpt[N], Fa[N];

void DFS (int u, int fa) {
	dpt[u] = dpt[fa] + 1;
	Fa[u] = fa;
	for (int v : g[u]) {
		if (v == fa) continue;
		DFS(v, u);
	}
	return;
}

vector <int> Get (int x, int y) {
	vector <int> v;
	if (dpt[x] < dpt[y]) swap(x, y);
	while (dpt[x] > dpt[y]) {
		v.push_back(x);
		x = Fa[x]; 
	}
	if (x == y) {
		v.push_back(x);
		return v; 
	}
	while (Fa[x] != Fa[y]) {
		v.push_back(x), v.push_back(y);
		x = Fa[x], y = Fa[y];  
	}
	v.push_back(x), v.push_back(y);  
	v.push_back(Fa[x]);
	return v; 
}

int F (int u, int v) {
	if (u == x) return v == u ? 1 : 2;
	return v == u ? 1 : (v == x ? 2 : 3);
}

signed main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios :: sync_with_stdio(0), cin.tie(0), cout.tie(0);
	
	cin >> c >> n;
	
	for (int i = 1, u, v; i < n; ++ i ) {
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);  
	}
	
	DFS(1, 0);
	
	cin >> m;
	
//	vector <int> v = Get(5, 6);
//	
//	for (int i : v) cout << i << ' ';
//	cout << endl; 

    if (n <= 10) {
		for (int i = 1; i <= n; ++ i ) {//cout << "RT" << i << endl; 
			idx = 0;
			for (int j = 1; j <= n; ++ j ) a[j] = O;
			dfs(i, 0);
			for (int j = 1; j <= n; ++ j ) b[j] = a[j];
			sort(b + 1, b + n + 1, cmp); 
			for (int j = 1; j <= n; ++ j ) {
				f[i][j] = lower_bound(b + 1, b + n + 1, a[j], cmp) - b;
				//cout << i << ' ' << j << ' ' << f[i][j] << endl; 
			} 
		}
    	while (m -- ) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			vector <int> u, v;
			if (ox == 0) u.push_back(s);
			else u = Get(s, t);
			if (oy == 0) v.push_back(t);
			else v = Get(s, t);
			int sum = 0;
			for (int x : u)
			    for (int y : v)
				    sum += f[x][y] <= r;//cout << x << ' ' << y << ' ' << f[x][y] << endl;
					  
			cout << sum << '\n';
		}
		return 0;
	}
	
	for (int i = 1; i <= n; ++ i )
	    if (g[i].size() == n - 1)
	        x = i;
	        
	while (m -- ) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		vector <int> u, v;
		if (ox == 0) u.push_back(s);
		else u = Get(s, t);
		if (oy == 0) v.push_back(t);
		else v = Get(s, t);
		int sum = 0;
		for (int x : u)
		    for (int y : v)
		        sum += F(x, y) <= r;
		        
		cout << sum << '\n';
	}
	 
	return 0;
}
