#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=510;
int flag[N][N];
void init(int c, int t) {
    return;
}
int nn,kk,now;
int mark[N];
vector<vector<int>> anss;
void dfs(int now,vector<int> ks){
	if(now>kk){
		int x=0;
		for(int i=0;i<kk;i++){
			for(int j=i+1;j<kk;j++){
				x+=flag[ks[i]][ks[j]];
			}
		}
		int y=kk*(kk-1)/2-x;
		if(x<y){
			now+=y-x;
			anss.push_back(ks);
			for(int i=0;i<kk;i++){
				for(int j=i+1;j<kk;j++){
					flag[ks[i]][ks[j]]^=1;
				}
			}
		}
		return ;
	}
	for(int i=1;i<=nn;i++)if(!mark[i]){
		mark[i]=1;
		ks.push_back(i);
		dfs(now+1,ks);
		ks.pop_back();
		mark[i]=0;
	}
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			flag[i][j]=0;
		}
	}
	for(int i=0;i<m;i++){
		flag[u[i]][v[i]]=flag[v[i]][u[i]]=1;
	}
	if(k==2){
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!flag[i][j]){
					invert(vector<int>{i,j});
				}
			}
		}
		return ;
	}
	if(n<=8){
		nn=n;
		now=m;
		kk=k;
		anss.clear();
		for(int i=1;i<=p;i++){
			int lst=now;
			vector<int> ddd;
			dfs(1,ddd);
			if(lst==now){
				break;
			}
		}
		report(now);
		for(vector<int> it:anss){
			invert(it);
		}
		return ;
	}
	report(n*(n-1)/2);
}
