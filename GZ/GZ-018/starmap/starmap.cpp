//GZ-018 遵义市第四中学 刘林志远 

#include "starmap.h"
#include <vector>
#include <algorithm>

int C,T;

void init(int c,int t) {
	C=c,T=t;
}

constexpr int maxn=510;

struct st{
	std::vector<int> p;
	int v;
	bool operator <(const st &s) const&{
		return v>s.v;
	}
};

std::vector<st> vec;

bool vis[maxn];

bool graph[maxn][maxn];

std::vector<int> s;

void dfs(int now,int lim,int n,int las) {
	if(now==lim+1) {
		int w=lim*(lim-1);
		for(auto x:s) {
			for(auto y:s) {
				if(x==y) continue;
				w-=2*graph[x][y];
			}
		}
		w/=2;
		vec.push_back({s,w});
		return;
	}
	for(int i = las+1; i <= n; i++) {
		if(vis[i]) continue;
		vis[i]=1;
		s.push_back(i);
		dfs(now+1,lim,n,i);
		vis[i]=0;
		s.pop_back();
	}
	return;
}

std::vector<st> act;

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v) {
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= n; j++) graph[i][j]=0;
	}
	for(int i = 0; i < m; i++) graph[u[i]][v[i]]=graph[v[i]][u[i]]=1;
	act.clear();
	while(1) {
		vec.clear();
		dfs(1,k,n,0);
		for(int i = 1; i < vec.size(); i++) {
			if(vec[i]<vec[0]) std::swap(vec[0],vec[i]);
		}
		if(vec[0].v<=0) break;
		m+=vec[0].v;
		for(auto x:vec[0].p) {
			for(auto y:vec[0].p) {
				if(x==y) continue; 
				graph[x][y]^=1;
			}
		}
		act.push_back(vec[0]);
		if(act.size()==p) {
			break;
		}
	}
	report(m);
	for(auto x:act) {
		invert(x.p);
	}
}
