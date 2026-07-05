#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int tu[510][510];
void init(int c,int t){
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	return;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	for(int i=0;i<m;i++){
		tu[u[i]][v[i]]=tu[v[i]][u[i]]=1;
	}
	
}

