#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int fir[510];
int ecnt=0;
struct edge{
	int to,nextt;
}e[500010];
int egd[510][510],du[510],vis[510];
void add(int u,int v){
	egd[u][v]=1;
	e[++ecnt].to=v,e[ecnt].nextt=fir[u],fir[u]=ecnt;
}
//void topo(){
		//why i want to do topo here?
//}
void init(int c,int t){
//	srand(time(0));
//	memset(fir,0,sizeof(fir));
//	ecnt=0;
//	for(int i=1;i<=m;i++){
//		add(u[i],v[i]);
//		add(v[i],u[i]);
//		du[u[i]]++,du[v[i]]++;
//	}
//	int ans=n*(n-1)/2;
	return;
}
int dp[510];
void dfs(int u){
	if(vis[u])return;
	vis[u]=1;
	for(int i=fir[u];i;i=e[i].nextt){
		int v=e[i].to;
		if(vis[v])continue;
		dfs(v);
		dp[u]^=dp[v],dp[u]+=dp[v];
		dp[u]&=1;
		dp[u]^=du[v];
	}
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	srand(time(0));
	memset(fir,0,sizeof(fir));
	ecnt=0;
	int mi=n+1;
	for(int i=1;i<=m;i++){
		add(u[i],v[i]);
		add(v[i],u[i]);
		du[u[i]]++,du[v[i]]++;
	}
	for(int i=1;i<=n;i++)
		mi=min(mi,du[i]);
	int ans=n*(n-1)/2;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=mi;j++){
			memset(vis,0,sizeof(vis));
			for(int l=1;l<=n;l++)du[l]-=j;
			for(int l=1;l<=n;l++){
				if(!vis[l])dfs(l);
				ans-=dp[l];
			}
			for(int l=1;l<=n;l++)du[l]+=j;
		}
	}
	report(ans);
	for(int i=1;i<=p;i++){
		vector<int>ve;
		int l=1;
		for(int j=1;j<=k;j++){
			ve.push_back(l);
			l+=rand(),l%=n,l++;
		}
		invert(ve);
	}
	return;
}

//bruh 3 constructive problem in 2 days
//i give up
//i want to write sth for a little score but how
//2 hard 4 me

//12:54:47
//T1 hui bei ka
//it output log^2 n most time but sometimes nlogn
//give up
//bruh so how to get task 1
//i have only a idea of O(2^(np)) 
//ok i will write some random thing
//"perm" is also re- ig
//how to use freopen in this kind of problem?
//bruh kiding?how to use freopen here?
//give up
