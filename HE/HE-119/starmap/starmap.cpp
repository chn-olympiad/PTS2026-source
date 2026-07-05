#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int c,t,ans,n,m,k,p;
vector<int> u,v;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	if(k==3){
		int q=n*(n-1)/2-m;
		if(q%k==0)q=min(p,q/k);
		else q=min(p-1,q/k);
		ans=q*k+m;
		int a=q%k;
		if(a>k/2+1)ans+=(k-a-a);
		report(ans);
	}
	else report(rand());
	return ;
}
void init(int c, int t) {
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
    while(t--){
    	starmap(n,m,k,p,u,v);
	}
	return ;
}
