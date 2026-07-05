#include<bits/stdc++.h>

using namespace std;

const int N = 1e5 + 5;

multiset<int>mp[N], kkk;
int dep[N], ans, s, t, ox, oy, r, u, v, vis[N], opt, n, flag, dist[N], f[21][N], q, deep[N];
vector<int>g[N];

void Dfs(int x, int fa){
	deep[x] = deep[fa] + 1;
	f[0][x] = fa;
	for(int i = 1; i < 20; ++i){
		f[i][x] = f[i - 1][f[i - 1][x]];
	}
	for(auto v : g[x]){
		if(v == fa)continue;
		Dfs(v, x);
	}
}

void dfs(int x, int fa){
	dep[x] = dep[fa] + 1;
	int son = 0;
	mp[x].clear();
	for(auto v : g[x]){
		//cout << v << '\n';
		if(v != fa){
			dfs(v, x);
			if(mp[v].size() > mp[x].size())swap(mp[x], mp[v]);
			for(auto k : mp[v]){
				mp[x].insert(k);
			}
			son++;
		}
	}
	if(son == 0){
		mp[x].insert(-dep[x]);
	}
	//cout << "!!!" << mp[x].size() << ' ' << x << '\n';
	if(x == t){
		kkk = mp[x];
	}
}

int LCA(int x, int y){
	if(deep[x] < deep[y])swap(x, y);
	int k = deep[x] - deep[y];
	for(int i = 19; ~i; i--){
		if(k & (1 << i)){
			x = f[i][x];
			y = f[i][y];
		}
	}
	if(x == y)return x;
	for(int i = 19; ~i; i--){
		if(f[i][x] != f[i][y]){
			x = f[i][x], y = f[i][y];
		}
	}
	return f[0][x];
}

bool Check(multiset<int> s1, multiset<int>s2, int dp1, int dp2){
	auto it1 = s1.begin(), it2 = s2.begin();
	for(; it1 != s1.end() && it2 != s2.end(); it1++, it2++){
		if(-(*it1) - dp1 != -(*it2) - dp2)return -(*it1) - dp1 > -(*it2) - dp2;
	}
	return it2 == s2.end() && it1 != s1.end();
}

void dfs2(int x, int fa){
	dep[x] = dep[fa] + 1;
	int son = 0;
	mp[x].clear();
	for(auto v : g[x]){
		if(v != fa){
			dfs2(v, x);
			if(mp[v].size() > mp[x].size())swap(mp[x], mp[v]);
			for(auto k : mp[v]){
				mp[x].insert(k);
			}
			son++;
		}
	}
	if(son == 0){
		mp[x].insert(-dep[x]);
	}
	ans += Check(mp[x], kkk, dep[x], dep[t]);
}

int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> opt >> n;
	for(int i = 1; i < n; ++i){
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
		vis[u]++, vis[v]++;
	}
	for(int i = 1; i <= n; ++i){
		if(vis[i] == n - 1)flag = i;
	}
	Dfs(1, 0);
	cin >> q;
	while(q--){
		cin >> s >> t >> ox >> oy >> r;
		if(r == 1){
			if(ox && oy){
				cout << dist[s] + dist[t] - 2 * dist[LCA(s, t)] + 1 << '\n';
			}
			else if(ox || oy){
				cout << "1\n";
			}
			else{
				cout << (s == t) << '\n';
			}
			continue;
		}
		ans = 0;
		dfs(s, 0);
		//cout << "!!!\n";
		dfs2(s, 0);
		cout << (ans + 1 <= r) << '\n';
	}
	return 0;
}
/*
0
3
1 2
2 3
1
2 3 0 0 2
*/
