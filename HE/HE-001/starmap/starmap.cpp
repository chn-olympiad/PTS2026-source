#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=610;
int n,m,k,p;
void init(int id,int T){}
void starmap(int In,int Im,int Ik,int Ip,vector<int>u,vector<int>v){
	n=In,m=Im,k=Ik,p=Ip;
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=1;i<=m;i++){
		e[u[i-1]].push_back(v[i-1]);
		e[v[i-1]].push_back(u[i-1]);
	}
	dfs(1,0);
}
