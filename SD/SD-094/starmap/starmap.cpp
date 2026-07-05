#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	vector<vector<int>> e;
	e.resize(n);
	for(int i=0;i<n;i++) e[i].resize(n);
	for(int i=0;i<m;i++){
		e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	}
	int ans=m;
	vector<pair<int,pair<int,int>>> Ans;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			for(int l=j+1;l<=n;l++){
				int now=0;
				now+=e[i][j]+e[j][l]+e[i][l];
				if(now<3-now){
					Ans.push_back(make_pair(i,make_pair(j,l)));
					ans-=now;
					ans+=3-now;
				}
			}
		}
	}
	report(ans);
	for(pair<int,pair<int,int>> x:Ans){
		invert(std::vector<int>{x.first,x.second.first,x.second.second});
	}
}
