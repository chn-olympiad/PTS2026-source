#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
using namespace std;
const int maxn=1e5+3;
int h[maxn][503],vis[maxn];
bool g[503][503];
void build_init(int n,int m,vector<int>u,vector<int>v){
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++)g[i][j]=0;
	}
	for(int i=0;i<m;i++){
		g[u[i]][v[i]]=g[v[i]][u[i]]=1;
	}
}
bool check(ll x,int k,int n){
	int res=0;
	for(int i=0;i<n;i++){
		if((x<<i)&1)res++;
	}
	return res==k;
}
void connect(int id,int k,int n){
	ll x=0;
	while(check(x,k,n)){
		x=rand();
		while(x>=(1ll<<n))x=rand();
	}
	int cnt=0;
	for(int i=0;i<n;i++){
		if((x<<i)&1)h[id][++cnt]=i+1;
	}
	for(int i=1;i<=cnt;i++){
		for(int j=i+1;j<=cnt;j++){
			if(i==j)continue;
			if(g[i][j])g[i][j]=g[j][i]=0;
			else g[i][j]=g[j][i]=1;
		}
	}
	return;
}
int work(int n,int m,int k){
	int x=(n*(n-1)/2);
	return (x-((n+x-m)%k));
}
void init(int c,int t){
	return;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	build_init(n,m,u,v);
	if(k==2){
		int ans=min((n*(n-1)/2),m+p);
		report(ans);
		int sum=m;
		if(sum==ans)return;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				if(i==j||g[i][j])continue;
				g[i][j]=g[j][i]=1;
				invert(vector<int>{i,j});
				sum++;
				if(sum==ans)return;
			}
		}
	}
	if(k==3){
		report(work(n,m,k));
		int vis[maxn],t[maxn],tz[maxn];
		int cnt=0,cntz=0;
		memset(vis,0,sizeof(vis));
		memset(t,0,sizeof(t));
		memset(tz,0,sizeof(tz));
		for(int i=0;i<m;i++){
			vis[u[i]]=vis[v[i]]=1;
			if(i>0)tz[++cntz]=i;
		}
		for(int i=1;i<=n;i++){
			if(!vis[i]){
				t[++cnt]=i;
				tz[++cntz]=i;
			}
		}
		int x=u[0],y=v[0];
		for(int i=1;i+2<=cntz;i++){
			invert(vector<int>{tz[i],tz[i+1],tz[i+2]});
		}
		for(int i=1;i<=cnt;i++){
			invert(vector<int>{x,y,t[i]});
		}
	}
	report(work(n,m,k));
}
