#include "starmap.h"

constexpr int N=1e6+9;


void init(int c,int t){}

void starmap(int n,int m,int k,int p,vector<int> ul,vector<int> vl){
	vector<vector<bool>> g(n,vector<bool>(m));
	vector<bool> vis(1<<());
	for(int i=0;i<m;i++){
		int u=ul[i],v=vl[i];
		if(u>v) swap(u,v);
		g[u][v]=1;
	}
}
