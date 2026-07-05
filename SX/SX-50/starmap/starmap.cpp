#include <bits/stdc++.h>
#include "starmap.h"
constexpr int N=600;
using namespace std;
bool g[N][N];
void init(int c,int t) {
	//gunmu
	//Mr. Guoyu Hou's mother
	//
	//otto's mom
	//rolling wood
	//stick mother
	//wooden stick
	//invisible object
}
			//point edge choose max
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	memset(g,0,sizeof g);
	for(int i=0;i<m;++i){
		g[u[i]][v[i]]=g[v[i]][u[i]]=1;
	}
	if(k==2){
		report(n*(n-1)>>1);
		for(int i=1;i<=n;++i){
			for(int j=1+i;j<=n;++j){
				if(i==j)continue;
				if(!g[i][j])invert(std::vector<int>{i,j});
			}
		}
	}
	else {
		report(p);
		invert(std::vector<int>{1,2});
	}
}

