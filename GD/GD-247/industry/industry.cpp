#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
int id, n, m, rt, tot, idx, dfn[15], a[15], deg[MAXN];
vector<int> e[MAXN], vec[15];
int fa[15];

int check(int x, int y, int r){
	if(x == rt){
		if(y == rt) return r >= 1;
		else return r >= 2;
	}else{
		if(x == y) return r >= 1;
		else if(y == rt) return r >= 2;
		else return r >= 3;
	}
}

void dfs(int u, int f){
	fa[rt] = f; dfn[++idx] = u; 
	for(int v : e[u]) if(v ^ f) dfs(v, u);
}
void dfs1(int u, int f){
	for(int v : e[u]) if(v ^ f){
		a[++tot] = v; dfs1(v, u);
	}
}

bool chk(int x, int y){
	int X = vec[x].size(), Y = vec[y].size();
	if(!X && !Y) return 0;
	else if(!Y) return 1;
	else if(!X) return -1;
	for(int i = 0; i < min(X, Y); ++i){
		int o = chk(vec[x][i], vec[y][i]);
		if(o == 1) return 1;
		else if(o == -1) return -1;
	}
	if(X == Y) return 0;
	else if(X > Y) return 1;
	else return -1;
}

signed main(){
	freopen("industry.in", "r", stdin), freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	cin >> id >> n;
	for(int i = 1, u, v; i < n; ++i) cin >> u >> v, e[u].push_back(v), e[v].push_back(u), deg[u]++, deg[v]++;
	rt = max_element(deg + 1, deg + n + 1) - deg;
	cin >> m;
	if(id == 0 || id == 5 || id == 6){
		while(m--){
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			idx = 0; dfs(s, 0);
			for(int u = n; u >= 1; --u){
				int i = dfn[u];
				vec[i].clear(); tot = 0;
				dfs1(i, fa[i]);
				for(int j = 1; j <= tot; ++j){
					for(int k = j + 1; k <= tot; ++j){
						if(chk(a[j], a[k]) == -1) swap(a[j], a[k]);
					}
				}
				for(int j = 1; j <= tot; ++j) vec[i].push_back(a[j]);
			}
			for(int i = 1; i <= n; ++i) a[i] = i;
			for(int i = 1; i <= n; ++i){
				for(int j = i + 1; j <= n; ++j){
					if(chk(a[i], a[j]) == -1) swap(a[i], a[j]);
				}
			}
			int pos = 0;
			for(int i = 1; i <= n; ++i) if(a[i] == t) pos = i;
			cout << (r >= pos) << '\n';
		}
		return 0;
	}
	while(m--){
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		vector<int> vec;
		if(s == t) vec.push_back(s);
		else if(s == rt || t == rt) vec.push_back(s), vec.push_back(t);
		else vec.push_back(s), vec.push_back(t), vec.push_back(rt);
		int ans = 0;
		if(ox == 1) for(int x : vec){
			if(oy == 1) for(int y : vec){
				ans += check(x, y, r);
			}else ans += check(x, t, r);
		}else{
			if(oy == 1) for(int y : vec){
				ans += check(s, y, r);
			}else ans += check(s, t, r);
		}
		cout << ans << '\n';
	}
	
	return 0;
}
