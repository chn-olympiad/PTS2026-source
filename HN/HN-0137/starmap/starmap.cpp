#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;

const int N = 100;

int ans, wyt, len, nn, mp[105][105], id[105][105], tot, now, kkk, pp;
queue<int>q;
map<int, int>vis;
map<int, pair<int, int>>pre;
vector<int>e;

void C(int x, int k){
	if(k > pp)return;
	if(vis.count(x))return ;
	vis[x] = k;
	q.push(x);
	len = 0;
	for(int i = 0; i < nn; ++i){
		len += bool(x & (1 << i));
	}
	if(len > ans){
		ans = len;
		wyt = x;
	}
}

void Dfs(int x){
	if(x == kkk)return ;
	Dfs(pre[x].first);
	vector<int>e;
	for(int i = 0; i < nn; ++i){
		if(pre[x].second & (1 << i))e.push_back(i + 1);
	}
	invert(e);
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
	nn = n;
	pp = p;
	vis.clear();
	for(int i = 1; i <= n; ++i){
		for(int j = 1; j <= n; ++j){
			mp[i][j] = 0;
		}
	}
	for(int i = 0; i < m; ++i){
		mp[u[i]][v[i]] = mp[v[i]][u[i]] = 1;
	}
	e.clear();
	tot = 0;
	for(int i = 0; i < (1 << n); i++){
		int cnt = 0;
		for(int j = 0; j < n; ++j){
			if(i & (1 << j))cnt++;
		}
		if(cnt == k)e.push_back(i);
	}
	kkk = 0;
	for(int i = 1; i <= n; ++i){
		for(int j = i + 1; j <= n; ++j){
			id[j][i] = id[i][j] = tot++;
			if(mp[i][j])kkk |= (1 << id[i][j]);
		}
	}
	C(kkk, 0);
	ans = 0;
	while(q.size()){
		auto u = q.front();
		q.pop();
		for(auto v : e){
			now = u;
			for(int i = 0; i < n; ++i){
				if(!(v & (1 << i)))continue;
				for(int j = i + 1; j < n; ++j){
					if(!(v & (1 << j)))continue;
					now ^= (1 << id[i + 1][j + 1]);
				}
			}
			pre[now] = {u, v};
			C(now, vis[u] + 1);
		}
	}
	report(ans);
	Dfs(wyt);
}

void init(int c, int t){
}

/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/

