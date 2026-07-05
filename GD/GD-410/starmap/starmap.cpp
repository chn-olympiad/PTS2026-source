#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
static int e[505][505];
void init(int c,int t){}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	for(int i=1;i<=n;++i){
		for(int j=1;j<=n;++j){
			e[i][j]=0;
		}
	}int now=m;
	for(int i=0;i<m;++i)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	vector<vector<int>>opt;
	auto flip=[&now](int u,int v){
		if(e[u][v])--now;
		else ++now;
		e[u][v]^=1,e[v][u]^=1;
	};
	if(k==3){
		for(int i=1;i<=n;++i){
			vector<int>p;
			int u=0,v=0;
			for(int j=i+1;j<=n;++j){
				if(!e[i][j]){
					p.push_back(j);
					for(int k=1;k<=n&&!u&&!v;++k){
						if(k==j||k==i)continue;
						if(!e[j][k]){
							u=j,v=k;
						}
					}
				}
			}if(p.size()&1){
				int w=0;
				for(int j:p){
					if(j==u)continue;
					if(w){
						flip(i,w),flip(i,j),flip(j,w);
						opt.push_back({i,j,w}),w=0;
					}else w=j;
				}if(u&&v){
					flip(i,u),flip(i,v),flip(u,v);
					opt.push_back({i,u,v});
				}
			}else{
				int w=0;
				for(int j:p){
					if(w){
						flip(i,w),flip(i,j),flip(j,w);
						opt.push_back({i,j,w}),w=0;
					}else w=j;
				}
			}
		}report(now);
		for(const auto&vec:opt)invert(vec);
	}
}