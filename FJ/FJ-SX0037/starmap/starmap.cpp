#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
bool flag[505][505],b[505],d[505];
int all,ans;
void init(int c, int t) {
    return;
}
void dfs(int dep,int cnt,int k,int n,int p){
	if(dep==all+1){
		int sum=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++)sum+=flag[i][j];
		}
		if(sum>ans){
			for(int i=0;i<=all;i++)d[i]=b[i];
			ans=sum;
		}
		return;
	}
	if(cnt==p)dfs(all+1,cnt,k,n,p);
	b[dep]=0;
	int cnt2=0;
	for(int i=0;i<n;i++)cnt2+=((dep>>i)&1);
	if(cnt2!=k){
		dfs(dep+1,cnt,k,n,p);
		return;
	}
	dfs(dep+1,cnt,k,n,p);
	for(int i=0;i<n;i++){
		if(!((dep>>i)&1))continue;
		for(int j=i+1;j<n;j++){
			if(!((dep>>j)&1))continue;
			flag[i+1][j+1]^=1;
		}
	}
	b[dep]=1;
	dfs(dep+1,cnt+1,k,n,p);
	for(int i=0;i<n;i++){
		if(!((dep>>i)&1))continue;
		for(int j=i+1;j<n;j++){
			if(!((dep>>j)&1))continue;
			flag[i+1][j+1]^=1;
		}
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	all=(1<<n)-1;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			flag[i][j]=0;
		}
	}
	for(int i=0;i<m;i++){
		flag[u[i]][v[i]]=1;
	}
	ans=0;
	dfs(0,0,k,n,p);
	report(ans);
	for(int i=0;i<=all;i++){
		if(d[i]){
			vector<int> s;
			for(int j=0;j<n;j++){
				if((i>>j)&1)s.push_back(j+1);
			}
			invert(s);
		}
	}
}
