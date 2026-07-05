#include <bits/stdc++.h> 
#include "starmap.h"
using namespace std;
const int N=508;
short mp[N][N];
int C;
void init(int c,int t){
	if (c>=5&&c<=7) C=1;
	else C=0;
	return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
//	report(n*(n-1)/2);
	memset(mp,0,sizeof(mp));
	if (k==3){
		for (int i=0;i<m;++i){
			if (u[i]>v[i]) swap(u[i],v[i]);
			mp[u[i]][v[i]]=1;
		}
		vector <vector<int> > ans;
		for (int i=1;i<n;++i)
			for (int j=i+1;j<n;++j)
				for (int o=j+1;o<=n;++o){
					if (mp[i][j]+mp[i][o]+mp[j][o]==0&&ans.size()<p){
						mp[i][j]^=1;
						mp[i][o]^=1;
						mp[j][o]^=1;
						ans.push_back(vector <int>{i,j,o}); 
					}
				}
		for (int i=1;i<n;++i)
			for (int j=i+1;j<n;++j)
				for (int o=j+1;o<=n;++o){
					if (mp[i][j]+mp[i][o]+mp[j][o]==1&&ans.size()<p){
						mp[i][j]^=1;
						mp[i][o]^=1;
						mp[j][o]^=1;
						ans.push_back(vector <int>{i,j,o}); 
					}
				}
		int Ans=0;
		for (int i=1;i<n;++i) for (int j=i+1;j<=n;++j) Ans+=mp[i][j];
		report(Ans);
		for (int i=0;i<ans.size();++i) invert(ans[i]);
	}
}
