#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t) {
    return;
}
int amn;
vector<int>tmp;
bool vis[510][510];
vector<vector<int> >rem;
int ans = 0, maxn = 0;
void dfs(int pos) {
	if(rem.size() >= amn)return;
	if(pos == tmp.size()) {
		int d = 0;
		for(int i = 0; i < tmp.size(); i++)
			for(int j = i + 1; j < tmp.size(); j++)
				if(vis[tmp[i]][tmp[j]])d--;
				else d++;
		if(d > 0) {
			ans += d;
			rem.push_back(tmp);
			for(int i = 0; i < tmp.size(); i++)
				for(int j = i + 1; j < tmp.size(); j++)
					vis[tmp[i]][tmp[j]] = !vis[tmp[i]][tmp[j]];
		}
		return;
	}
	int i = (pos != 0 ? tmp[pos - 1] + 1 : 1);
	for(; i <= maxn; i++)tmp[pos] = i, dfs(pos + 1);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	tmp.clear(), rem.clear();
	ans = m, maxn = n, amn = p;
	memset(vis, 0, sizeof(vis));
	for(int i = 1; i <= k; i++)tmp.push_back(0);
	for(int i = 0; i < m; i++) {
		if(u[i] > v[i])swap(u[i], v[i]);
		vis[u[i]][v[i]] = 1;
	}
	while(1) {
		int las = ans;
		dfs(0);
		if(las == ans)break;
	}
	report(ans);
	for(int i = 0; i < rem.size(); i++)invert(rem[i]);
}