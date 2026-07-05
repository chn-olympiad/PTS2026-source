#include<bits/stdc++.h>
using namespace std;
#include "starmap.h"
int g[510][510],ok,f[510];
vector<vector<int>>ans;
void init(int c,int t){
	ok=(c>=5&&c<=7);
    return;
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
	ans.clear();
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)g[i][j]=1;
    for(int i=0;i<m;i++)g[min(u[i],v[i])][max(u[i],v[i])]=0;
    for(int i=1;i<=n;i++)f[i]=g[1][i];
    for(int i=2;i<=n;i++)for(int j=i+1;j<=n;j++)if(g[i][j])ans.push_back({1,i,j}),f[i]^=1,f[j]^=1;
    int all=0;
    for(int i=1,pre=0;i<=n;i++){
    	if(f[i]){
    		all++;
    		if(pre)ans.push_back({1,pre,i}),pre=0;
    		else pre=i;
		}
	}
	report(n*(n-1)/2-(all+1)/2);
	for(auto t:ans)invert(t);
}
