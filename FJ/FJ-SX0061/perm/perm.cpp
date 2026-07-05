#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return;
}
bool vis[105],book[105][105];
int l[105][105],ans[105];
set<int>s[105];
bool viss=false;
void dfs(int k,int n){
	if(viss)return;
	if(k==n){
		viss=true;
		return;
	}
	for(int i=0;i<n&&!viss;++i)if(!book[k][i])if(!vis[i]){
		for(int u=0;u<=k;++u){
			if(k==n-1&&u==0)continue;
			s[u].erase(i);
			if(l[u][k]!=*s[u].begin()){
				for(int v=0;v<=k;++v)if(!(k==n-1&&0==v))s[v].emplace(i);
				goto kun;
			}
		}
		if(1<0)kun:continue;
		vis[i]=true,ans[k]=i,dfs(k+1,n);
		vis[i]=false;
		for(int v=0;v<=k;++v)if(!(k==n-1&&0==v))s[v].emplace(i);
	}
	return;
}
vector<int> perm(int n) {
	for(int i=0;i<n;++i)for(int j=0;j<n;++j)l[i][j]=-1,book[i][j]=false;
	for(int i=0;i<n;++i){
		for(int j=i;j<n;++j){
			if(i==0&&j==n-1)continue;
			l[i][j]=query(i,j);
			if(i==j){
				if(l[i][j]==1)for(int u=1;u<n;++u)book[i][u]=true;
				else book[i][0]=true;
			}else{
				for(int u=j;u>=i;--u)book[u][l[i][j]]=true;
				if(l[i][j-1]!=l[i][j]){
					for(int u=0;u<n;++u)if(u!=l[i][j])book[j][u]=true;
				}
				if(l[i][j]!=l[i-1][j]){
					for(int u=0;u<n;++u)if(u!=l[i-1][j])book[i-1][u]=true;
				}
			}
		}
	}
	for(int i=0;i<n;++i)s[i].clear();
	for(int i=0;i<n;++i)for(int j=0;j<n;++j)s[i].emplace(j);
	viss=false,dfs(0,n);
	vector<int>cnt;
	cnt.clear();
	for(int i=0;i<n;++i)cnt.emplace_back(ans[i]);
    return cnt;
}
