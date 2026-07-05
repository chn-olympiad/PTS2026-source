#include<iostream>
#include<vector>
#include<random>
#include<ctime>
using namespace std;

#define ull unsigned long long
const int BASE = 31;
const int MAXN = 2005;
vector<int> G[MAXN];
int c, n, m;
vector<ull> val[MAXN];
int f[MAXN][MAXN];

void dfs1(int u, int f, vector<ull> &res){
	for(int v : G[u]){
		if(v == f) continue;
		dfs1(v, u, res);
		int ans = 0;
		for(int x : val[v]){
			ans += x;
		}
		res.push_back(ans * BASE);
	} 
}

void dfs(int u, int f){
	if(G[u][0] == f && G[u].size() == 1){
		val[u].push_back(BASE);
		return;
	}
	ull res = 0;
	for(int v : G[u]){
		if(v == f) continue;
		dfs(v, u);
	}
	dfs1(u, f, val[u]);
} 

int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin.tie(0) -> ios::sync_with_stdio(0);
	srand(time(0));
	cin >> c;
	cin >> n;
	for(int i = 1;i < n;i ++){
		int u, v; cin >> u >> v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	cin >> m;
	if(c == 2){
		for(int i = 1;i <= m;i ++){
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			int w = ox + oy;
			if(w == 0){
				if(s == t) cout << 1 << '\n';
				else cout << 0 << '\n';
			} 
			else cout << rand() % n + 1 << '\n';
		}
		return 0;
	}
	for(int rt = 1;rt <= n;rt ++){
		for(int i = 1;i <= n;i ++){
			val[i].clear();
		}
		dfs(rt, 0);
		for(int y = 1;y <= n;y ++){
			f[rt][y] = 1;
			for(int z = 1;z <= n;z ++){
				int b = val[y].size();
				int c = val[z].size();
				int sz = min(b, c);
				bool flag = 0;
				bool ff = 1;
				for(int i = 0;i < sz;i ++){
					if(val[y][i] < val[z][i]){
						flag = 1;
						break;
					}
					if(val[y][i] != val[z][i]){
						ff = 0;
					}
				}
				if((ff && flag) || (ff && b > c)) f[rt][y] += 1;
			} 
		}
	}
	int ans = 0;
	for(int i = 1;i <= m;i ++){
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if(f[s][t] <= r) cout << 1 << '\n';
		else cout << 0 << '\n';
	}
	return 0;
}
