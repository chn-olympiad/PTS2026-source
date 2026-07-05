#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t){
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	int l[509][509];
    std::vector<int> to[509];
    for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			l[i][j]=0;
    for(int i=0;i<m;i++){
		to[u[i]].push_back(v[i]);
		to[v[i]].push_back(u[i]);
		l[u[i]][v[i]]=l[v[i]][u[i]]=1;
	}
	int ans=n*(n-1);
	for(int i=1;i<=n;i++)
		if(to[i].size()%2==1) ans--;
	ans=ans/2;
	report(ans);
	for(int i=1;i<=n;i++){
		std::vector<int> now;
		for(int j=1;j<=n;j++){
			if(i==j) continue;
			if(l[i][j]==1) continue;
			now.push_back(j);
		}
		int len=now.size();
		for(int j=0;j<len/2;j++){
			int s=now[j*2],t=now[j*2+1];
			invert(std::vector<int>{i,s,t});
			l[i][s]=1-l[i][s]; l[s][i]=1-l[s][i];
			l[s][t]=1-l[s][t]; l[t][s]=1-l[t][s];
			l[i][t]=1-l[i][t]; l[t][i]=1-l[t][i];
		}
	}
}
