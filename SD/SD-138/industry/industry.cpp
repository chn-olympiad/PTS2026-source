#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#define ll long long
using namespace std;
const int MAXN = 1e6 + 5;
const int INF = 1e9 + 5;

int n;
vector<int> E[MAXN];
int in[MAXN];

void Solve_1() {
	int T; cin >> T;
	int center;
	for(int i = 1; i <= n; i ++) if(in[i] > in[i - 1]) center = i;
	while(T --) {
		int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
		int rank, ans;
		if(!ox && !oy) {
			if(s == center) ans = (t == center ? 1 : (2 <= r));
			else ans = (t == center ? (2 <= r) : (3 <= r));
		}
		else if(ox && !oy) {
			if(s == center) ans = (t == center ? 1 : (2 <= r) + 1);
			else ans = (t == center ? 1 + (2 <= r) : 1 + (2 <= r) + (3 <= r));
		}
		else if(!ox && oy) {
			if(s == center) ans = (t == center ? 1 : 1 + (2 <= r));
			else {
				if(t == center) ans = 1 + (2 <= r);
				else if(t == s) ans = 1;
				else ans = 1 + (2 <= r) + (3 <= r);
			}
		}
		else {
			if(s == t) ans = 1;
			else if(s == center || t == center) {
				ans = 1 + (2 <= r) + 1 + (2 <= r);
			}
			else {
				ans = 1 + (2 <= r) + (3 <= r) + (2 <= r) + 1 + (2 <= r) + 1 + (2 <= r) + (3 <= r);
			}
		}
		cout << ans << "\n";
	}
	return ;
}

int Dep[MAXN], F[MAXN], Top[MAXN], Son[MAXN], Siz[MAXN];

void Dfs1(int u, int Fa) {
	Siz[u] = 1; Dep[u] = Dep[Fa] + 1; F[u] = Fa;
	for(auto v : E[u]) {
		if(v == Fa) continue ;
		Dfs1(v, u);
		if(Siz[v] > Siz[Son[u]]) Son[u] = v;
		Siz[u] += Siz[v];
	}
	return ;
}

void Dfs2(int u, int tp) {
	Top[u] = tp;
	if(!Son[u]) return ;
	Dfs2(Son[u], tp);
	for(auto v : E[u]) {
		if(v == F[u] || v == Son[u]) continue ;
		Dfs2(v, v);
	}
	return ;
}

int LCA(int x, int y) {
	while(Top[x] != Top[y]) Dep[Top[x]] > Dep[Top[y]] ? x = F[Top[x]] : y = F[Top[y]];
	return Dep[x] > Dep[y] ? y : x;
}

void Solve_2() {
	int T; cin >> T;
	Dfs1(1, 0);
	Dfs2(1, 1);
	while(T --) {
		int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
		int ans;
		if(!ox && !oy) ans = (t == s);
		else if(!ox && oy) ans = 1;
		else if(ox && !oy) ans = 1;
		else {
			int lca = LCA(s, t);
			ans = Dep[s] - Dep[lca] + Dep[t] - Dep[lca] + 1;
		}
		cout << ans << "\n";
	}
	return ;
}

vector<int> G[MAXN];
 
void Dfs3(int u) {
	int maxx = 0;
	for(auto v : E[u]) {
		if(v == F[u]) continue ;
		if(Siz[v] > maxx) maxx = Siz[v];
	}
	maxx = max(maxx, n - Siz[u]);
	for(auto v : E[u]) {
		if(v == F[u]) {
			if(n - Siz[u] == maxx) G[u].push_back(v);
		}
		if(Siz[v] == maxx) G[u].push_back(v);
	}
	for(auto v : E[u]) if(v != F[u]) Dfs3(v);
	return ;
}

void Solve_3() {
	int T; cin >> T;
	Dfs1(1, 0); Dfs3(1);
	while(T --) {
		int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
		int ans = 0;
		if(s == t) ans = 1;
		else {
			for(auto v : G[s]) if(v == t) ans = 1;
		}
		cout << ans << "\n";
	}
	return ;
}

void Dfs4(int u, int Fa) {
	Siz[u] = 1;
	for(auto v : E[u]) {
		if(v == Fa) continue ;
		Dfs4(v, u);
		Siz[u] += Siz[v];
	}
	return ;
}

void Solve_4() {
	int T; cin >> T;
	while(T --) {
		int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
		for(int i = 1; i <= n; i ++) Siz[i] = 0;
		Dfs4(s, 0);
		int ans = 0; int cnt = 0;
		for(int i = 1; i <= n; i ++) if(Siz[i] > Siz[t]) cnt ++;
		cout << (cnt + 1 <= r) << "\n";
	}
	return ;
}


int main() {
	
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	int id; cin >> id;
	cin >> n;
	for(int i = 1; i < n; i ++) {
		int u, v; cin >> u >> v;
		E[u].push_back(v);
		E[v].push_back(u);
		in[u] ++, in[v] ++;
	}
	if(id == 1) Solve_1();
	else if(id == 2) Solve_2();
	else if(id <= 4) Solve_3();
	else if(id <= 20) Solve_4();
	
	return 0;
	
}

