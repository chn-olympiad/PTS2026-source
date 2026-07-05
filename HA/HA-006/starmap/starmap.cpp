#include<bits/stdc++.h>	
#include "starmap.h"
using namespace std;
#define ll long long 
void init(int c, int t) {
    return;
}
const int N = 10;
ll bas[N * N / 2];
vector<ll> fbs[N * N / 2];
ll edg[N][N];
bool flag[N * N];
ll tot;
ll cnt;
ll red;
unordered_map<ll, ll> mp;
void add(ll now, ll id){
	vector<ll> tl;
	tl.clear();
	tl.push_back(id);
	for(int i = tot - 1; i >= 0; i--){
		if(now & (1ll << i)){
			if(!bas[i]){
				bas[i] = now;
				for(auto y: tl){
					fbs[i].push_back(y);
				}
				return ;
			}
			else{
				for(auto y: fbs[i]){
					tl.push_back(y);			
				}
				now ^= (bas[i]);
			}
		}
	}
	tl.clear();
}
ll rid = 0;
ll ans = 0;
ll val = 0;
ll pid = 0;
void dfs(ll now){
	if(now >= tot){
		if(__builtin_popcountll(val ^ red) > ans){
			pid = rid;
			ans = max(ans, (ll)__builtin_popcountll(val ^ red));
		}
		return ;
	}
	
	if(bas[now]){
		rid ^= (1ll << now);
		val ^= bas[now];
		dfs(now + 1);
		rid ^= (1ll << now);
		val ^= bas[now];
		dfs(now + 1);
	}
	else{
		dfs(now + 1);
	}
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	tot = 0;
	cnt = 0;
	red = 0;
	val = 0;
	rid = 0;
	pid = 0;
	ans = 0;
	mp.clear();
	for(int i = 0; i <= (n * n) / 2; i++){
		bas[i] = 0;
		fbs[i].clear();
	}
	for(int i = 1; i <= n; i++){
		for(int j = i + 1; j <= n; j++){
			edg[i][j] = (tot ++);
		}
	}
	for(int i = 0; i < m; i++){
		red += (1ll << edg[u[i]][v[i]]);
	}
	for(int i = 0; i < (1ll << n); i++){
		if(__builtin_popcountll(i) != k) continue;
		ll  nv = 0;
		for(int j = 1; j <= n; j++){
			if(!(i & (1ll << (j - 1)))) continue;
			for(int k = j + 1; k <= n; k++){
				if(!(i & (1ll << (k - 1)))) continue;
				nv += (1ll << edg[j][k]);
			}
		}
		add(nv, ++cnt);
		mp[cnt] = i;
		flag[cnt] = 0;
	}
	dfs(0);
	report(ans);
	for(int i = 0; i < tot; i++){
		if(pid & (1ll << i)){
			for(auto y: fbs[i]){
				flag[y] ^= 1;
			}
		}
	}
	for(int i = 1; i <= cnt; i++){
		if(flag[i]){
			int tru = mp[i];
			vector<int> rbs; rbs.clear();
			for(int j = 1; j <= n; j++){
				if(tru & (1ll << (j - 1))){
					rbs.push_back(j);
				}
			}
			invert(rbs);
		}
	}
}
