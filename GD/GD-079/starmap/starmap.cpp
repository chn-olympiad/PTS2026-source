#include<bits/stdc++.h>
#include "starmap.h"
const int MAXN=500;
int d[MAXN+5];
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	for(int i=1;i<=n;i++) d[i]=n-1;
	for(int i=0;i<m;i++){
		d[u[i]]--;d[v[i]]--;
	}
	int tot=n*(n-1);
	if(k!=2) for(int i=1;i<=n;i++) if(d[i]&1) tot--;
	report(tot/2);
}
void init(int c,int t){
	return ;
}
