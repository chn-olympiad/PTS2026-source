#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
constexpr int N=505;
bitset<N>e[N];
int tot=0;
int c_;
void init(int c, int t) {
	c_=c;
    return;
}
//void dfs(int x){
//	if(x==)
//	dfs(x+1);
//}
void starmap(int n, int m, int k, int p, vector<int> u,
    vector<int> v) {
    for(int i=1;i<=n;i++){
    	e[i]=0;
	}	
    for(int i=1;i<=m;i++){
    	e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    	tot++;
	}
//	dfs(1);
}
