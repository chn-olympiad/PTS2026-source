#include<bits/stdc++.h>
#include "starmap.h"
void init(int c,int t){
	return;
}
int map[510][510],cnt;
std::vector<std::array<int,3>> vec;
std::vector<int> ans[124800];
inline bool cmp(std::array<int,3> x,std::array<int,3> y){
	int sum1=map[x[0]][x[1]]+map[x[0]][x[2]]+map[x[1]][x[2]];
	int sum2=map[y[0]][y[1]]+map[y[0]][y[2]]+map[y[1]][y[2]];
	return sum1<sum2;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	for(int i=1;i<=n;++i) for(int j=1;j<=n;++j) map[i][j]=0;
	for(int i=1;i<=n;++i) map[i][i]=1;
	for(int i=1;i<=m;++i) map[u[i-1]][v[i-1]]=map[v[i-1]][u[i-1]]=1;
	cnt=0; int tot=0,ma=m; vec.clear();
	for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j) for(int K=j+1;K<=n;++K) vec.push_back({i,j,K});
	while(tot<p){
		std::stable_sort(vec.begin(),vec.end(),cmp);
		int sum=map[vec[0][0]][vec[0][1]]+map[vec[0][0]][vec[0][2]]+map[vec[0][1]][vec[0][2]];
		if(sum==3||sum==2) break;
		ma+=(3-sum)-sum; tot++; ans[tot].clear();
		for(auto y:vec[0]) ans[tot].push_back(y);
		map[vec[0][0]][vec[0][1]]^=1;
		map[vec[0][0]][vec[0][2]]^=1;
		map[vec[0][1]][vec[0][2]]^=1;
	}
	report(ma);
	for(int i=1;i<=tot;++i) invert(ans[i]);
}
//追忆wph，愿QL，可以找到好的wjl