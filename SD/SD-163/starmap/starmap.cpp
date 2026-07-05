#include<bits/stdc++.h>
#include "starmap.h"
#define maxn 
#define pii std::pair<int,int>
#define pb push_back
#define fi first
#define se second
int C,T,mp[505][505];
void init(int c,int t){
	C=c,T=t;
}
std::vector<std::vector<int> > ans;
std::queue<pii> que;
void change(int i,int j,int k){
	if(k<j) std::swap(j,k);
	if(j<i) std::swap(j,i);
	if(k<j) std::swap(j,k);
	if(mp[i][j]+mp[j][k]+mp[i][k]>=2) return; 
	mp[i][j]^=1,mp[i][k]^=1,mp[j][k]^=1;
	if(!mp[i][j]) que.push({i,j});
	if(!mp[j][k]) que.push({j,k});
	if(!mp[i][k]) que.push({i,k});
	std::vector<int> tt;
	tt.pb(i),tt.pb(j),tt.pb(k);
	ans.pb(tt);
}
void starmap(int n,int m,int K,int p,
	std::vector<int> U,std::vector<int> V){
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) mp[i][j]=0;
	for(int i=0;i<=m-1;i++){
		mp[U[i]][V[i]]=mp[V[i]][U[i]]=1;
	}
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				change(i,j,k);
			}
		}
	}
	while(!que.empty()){
		pii e=que.front();que.pop();
		int i=e.fi,j=e.se;
		for(int k=1;k<=n;k++){
			if(k==i||k==j) continue;
			change(i,j,k);
		}
	}
	int tot=0;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			tot+=mp[i][j];
		}
	}
	report(tot);
	for(auto e:ans) invert(e);
	ans.clear();
}
/*

*/

