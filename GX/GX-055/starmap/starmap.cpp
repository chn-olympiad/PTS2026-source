#include "starmap.h"
#include <cstring>
using namespace std;
bool g[505][505] , vis[505];
int p[505] , mx , cnt = 0;
vector<int> per[505];
void init(int c, int t) {
    return;
}
void dfs(int dep , int n , int k){
	if(dep == k + 1){
		int c0 = 0 , c1 = 0;
		for(int i = 1 ; i <= k ; ++i){
			for(int j = i + 1 ; j <= k ; ++j){
				if(g[p[i]][p[j]]) c1++;
				else c0++;
			}
		}
		if(c0 > c1){
			mx += c0 - c1;
			cnt++;
			for(int i = 1 ; i <= k ; ++i) per[cnt].push_back(p[i]);
		}
		return;
	}
	for(int i = 1 ; i <= n ; ++i){
		if(!vis[i]){
			p[dep] = i;
			vis[i] = true;
			dfs(dep + 1 , n , k);
			vis[i] = false;
		}
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	memset(g , false , sizeof g);
	memset(vis , false , sizeof vis);
	for(int i = 0 ; i < m ; ++i)
		g[u[i]][v[i]] = true;
	mx = m; cnt = 0;
	for(int i = 1 ; i <= 505 ; ++i) per[i].clear();
	dfs(1 , n , k);
    report(mx);
    for(int i = 1 ; i <= cnt ; ++i) invert(per[i]);
    return;
}
