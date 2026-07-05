#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=510;
int flag[N][N];
void init(int c,int t){
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int> v){
	vector<vector<int>>res;
	memset(flag,0,sizeof flag);
	for(int i=0;i<m;i++){
		if(u[i]>v[i])
			swap(u[i],v[i]);
		flag[u[i]][v[i]]=1;
	}
	if(k==3){
		for(int i=2;i<n;i++)
			for(int j=i+1;j<=n;j++)
				if(!flag[i][j]){
					flag[i][j]=1;
					flag[1][i]^=1;
					flag[1][j]^=1;
					res.push_back({1,i,j});
				}
		int last=0,ans=0;
		for(int i=2;i<=n;i++)
			if(!flag[1][i]){
				if(!last)
					last=i;
				else{
					flag[1][last]=flag[1][i]=1;
					flag[last][i]=0;
					res.push_back({1,last,i});
					last=0;
				}
			}
		for(int i=1;i<n;i++)
			for(int j=i+1;j<=n;j++)
				ans+=flag[i][j];
		report(ans);
		for(auto it:res)
			invert(it);
	}
}
//int main(){
//	return 0;
//}
