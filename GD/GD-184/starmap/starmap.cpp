#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int Ans,g[N][N];
vector<vector<int>> ans,vg;
int calc(vector<int> &t){
	int cnt=0;
	for(int i=0;i<(int)t.size();i++){
		for(int j=i+1;j<(int)t.size();j++){
			cnt+=g[t[i]][t[j]];
		}
	}
	return cnt;
}
void update(vector<int> &t){
	for(int i=0;i<(int)t.size();i++){
		for(int j=i+1;j<(int)t.size();j++){
			g[t[i]][t[j]]^=1;
		}
	}
}
void init(int c,int t){
	return ;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) g[i][j]=0;
	}
	for(int i=0;i<m;i++){
		g[u[i]][v[i]]=1;
	}
	if(n<=18){
		Ans=m; 
		ans.clear();
		vg.clear();
		for(int S=0;S<(1<<n);S++){
			vector<int> t={};
			for(int i=0;i<n;i++){
				if((S>>i)&1) t.push_back(i+1);
			}
			if(k==(int)t.size()) vg.push_back(t);
		}
		while(p--){
			int cnt=k*(k-1)/2+1;
			vector<int> mt;
			for(auto t:vg){
				int ncnt=calc(t);
				if(ncnt<cnt){
					cnt=ncnt;
					mt=t;
				}
			}
			if(k*(k-1)/2-cnt-cnt<0) break;
			Ans+=k*(k-1)/2-cnt-cnt;
			ans.push_back(mt);
			update(mt);
		}
	}
	report(Ans);
//	printf("***\n");
	for(auto i:ans){
//		for(auto j:i) printf("%d ",j);
//		printf("\n");
		invert(i);
	}
}
