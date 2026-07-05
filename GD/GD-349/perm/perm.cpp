#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int test_id;
void init(int c,int t){ test_id=c; return; }
const int N=1e2+10,M=3e4+10;
vector<int>ans;
int res[N][N],rn,poi[M];
bool vis[M]; bitset<N>bs;
bool dfs(int p){
	if(p>=rn) return 1;
	if(ans[p]!=-1) return dfs(p+1);
	for(int i=1;i<rn;i++)if(!vis[i]){
		vis[i]=1; ans[p]=i; int mex=0; 
		bs.reset();
		bool fl=1;
		for(int j=p;~j;j--){
			bs[ans[j]]=1;
			while(bs[mex]) ++mex;
			if(mex!=res[j][p]) fl=0;
		}
		if(fl){ if(dfs(p+1)) return 1; }
		vis[i]=0; ans[p]=-1;
	}
	return 0;
}
vector<int>perm(int n){
	rn=n;
	ans.clear();
	for(int i=0;i<n;i++) ans.push_back(-1);
	if(n<=10){
		int p=-1;
		for(int i=0;i<n;i++)for(int j=i;j<n;j++)
			res[i][j]=query(i,j);
		for(int i=0;i<n;i++) if(res[i][i])
			ans[i]=0;
		memset(vis,0,sizeof(vis));
		vis[0]=1;
		dfs(0);
	}else if(test_id==9||test_id==10){
		res[0][0]=1;
		memset(vis,0,sizeof(vis));
		for(int i=1;i<n;i++)
			res[0][i]=query(0,i), poi[i]=0;
		ans[0]=0;
		for(int i=1;i<n;i++) poi[res[0][i]]=max(poi[res[0][i]],i);
		int u=n-1;
		for(int i=n-1;i>0;i--)if(poi[i])
			ans[u--]=i, vis[i]=1;
		u=n-1;
		for(int i=1;i<n;i++) if(ans[i]==-1){
			while(vis[u]) --u;
			ans[i]=u; vis[u]=1;
		}
	}
	return ans;
} 
