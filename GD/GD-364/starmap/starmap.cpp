#include<bits/stdc++.h>
#include "starmap.h"
void init(int c,int t){
	return ;
}
int cnt,tot=0,fl=1,flag[1010];
vector<int>que[50101][801];
void dfs(int now,int sum,int k,int tt){
	if(sum==k){
		if(k*k-k>=4*tt){
			fl=1;
			
		}
		else{
			ans=ans-tt+(k*k-k)/2-tt;
			for(int i=0;i<que[tot].size();i++){
				for(int j=i+1;j<que[tot].size();j++){
					mp[i][j]^=1;
				}
			}
		}
		return;
	}
	int minn=1000000000,nam=0;
	for(int i=1;i<=n;i++){
		if(flag[i])continue;
		int ll=0;
		for(int j=0;j<que[tot].size();j++){
			if(ll>minn)continue;
			int a=min(i,que[tot][j]),b=max(i,que[tot][j]);
			if(mp[a][b])ll++;
		}
		if(ll<minn){
			minn=ll;
			nam=i;
		}
	}
	que[tot].push_back(nam); 
	dfs(nam,sum+1,k,tt+minn);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int mp[1010][1010]={};
    for(int i=0;i<m;i++){
    	int x=min(u[i],v[i]),y=max(u[i],v[i]);
    	mp[x][y]=1;
	}
	fl=1;
	while(fl){
		tot++;
		for(int i=1;i<=n;i++){
			cnt=0;
			for(int i=1;i<=n;i++)flag[i]=0;
			que[tot].push_back(i);
			flag[i]=1;
			dfs(i,1,k,0);
		}
	}
	report(ans);
	for(int i=1;i<=tot;i++){
		invert(que[i]);
	}
}
