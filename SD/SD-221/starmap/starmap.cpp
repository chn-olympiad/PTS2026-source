#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
	return;
}
const int N=505;
int cnt[N];
vector<int>g[N];
bool b[N][N];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	if(k!=3){
		if(k%2==0){
			report(n*(n-1)/2);
			return ;
		}
		else {
			k=3;
		}
	}
	int ans=0;
	memset(b,0,sizeof(b));
	for(int i=1;i<=n;i++)g[i].clear();
	for(int i=1;i<=m;i++){
//		if(u[i-1]>v[i-1])swap(u[i-1],v[i-1]);
		g[u[i-1]].push_back(v[i-1]);
		g[v[i-1]].push_back(u[i-1]);
	}
	for(int i=1;i<=n;i++){
//		int cntt=0;
		for(int j=0;j<g[i].size();j++){
			b[i][g[i][j]]=1;
		}
		ans+=(n-1-g[i].size())%2;
	}
	report(n*(n-1)/2-ans/2);vector<int>pp;
	for(int i=1;i<=n;i++){
		int p=0;
		for(int j=1;j<=n;j++){
			if(i==j)continue;
			if(b[i][j]==0){
				if(!p)p=j;
				else {
					pp.clear();
					pp.push_back(i);
					pp.push_back(j);
					pp.push_back(p);
					b[i][j]^=1;b[j][i]^=1;
					b[i][p]^=1;b[p][i]^=1;
					b[j][p]^=1;b[p][j]^=1;
					p=0;
					invert(pp);
				}
			}
		}
	}
}
