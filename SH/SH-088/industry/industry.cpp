#include <bits/stdc++.h>
using namespace std;
#define int long long
int c, n, m, rt, dep[100005], fa[100005][25];
vector<int>g[100005];
void dfs(int now, int pre){
	dep[now] = dep[pre] + 1;
	fa[now][0] = pre;
	for (int i = 0; i < g[now].size(); i++){
		int nxt = g[now][i];
		if (nxt == pre){
			continue;
		}
		dfs(nxt, now);
	}
}
int __lca(int a, int b){
	if (dep[a] < dep[b]){
		swap(a, b);
	}
	for (int i = 20; i >= 0; i--){
		if (dep[fa[a][i]] >= dep[b]){
			a = fa[a][i];
		}
	}
	if (a == b){
		return a;
	}
	for (int i = 20; i >= 0; i--){
		if (fa[a][i] != fa[b][i]){
			a = fa[a][i];
			b = fa[b][i];
		}
	}
	return fa[a][0];
}
signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for (int i = 1; i < n; i++){
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for (int i = 1; i <= n; i++){
		if (g[i].size() != 1){
			rt = i;
		}
	}
	if (c == 2){
		dfs(1, 0);
		for (int i = 1; i <= 20; i++){
			for (int j = 1; j <= n; j++){
				fa[j][i] = fa[fa[j][i - 1]][i - 1];
			}
		}
	}
	cin >> m;
	while (m--){
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (s == t){
			cout << 1 << endl;
			continue;
		}
		if (c == 1){
			if (ox == oy){
				if (ox == 0){
					if (s == rt){
						if (r >= 2){
							cout << 1 << endl;
						}
						else{
							cout << 0 << endl;
						}
					}
					else{
						if (t == rt){
							if (r >= 2){
								cout << 1 << endl;
							}
							else{
								cout << 0 << endl;
							}
						}
						else{
							if (r >= 3){
								cout << 1 << endl;
							}
							else{
								cout << 0 << endl;
							}
						}
					}
				}
				else{
					if (s == rt || t == rt){
						if (r >= 2){
							cout << 4 << endl;
						}
						else{
							cout << 2 << endl;
						}
					}
					else{
						if (r >= 3){
							cout << 9 << endl;
						}
						else if (r == 2){
							cout << 7 << endl;
						}
						else{
							cout << 3 << endl;
						}
					}
				}
			}
			else{
				if (s == rt || t == rt){
					if (r >= 2){
						cout << 2 << endl;
					}
					else{
						cout << 1 << endl;
					}
				}
				else{
					if (r >= 3){
						cout << 3 << endl;
					}
					else if (r == 2){
						cout << 2 << endl;
					}
					else{
						cout << 1 << endl;
					}
				}
			}
		}
		else{
			if (ox == 1 && oy == 1){
				int lca = __lca(s, t);
				cout << dep[s] + dep[t] - dep[lca] * 2 + 1 << endl;
			}
			else if (ox == 0 && oy == 0){
				cout << 0 << endl;
			}
			else{
				cout << 1 << endl;
			}
		}
	}
    return 0;
}

