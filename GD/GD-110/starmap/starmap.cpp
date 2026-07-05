#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
using namespace std;
const int N=1010101;
ll a[N],dis[510][510],ans,tot,vis[N];
queue<ll>q[510];
void init(int c,int t){return;}
void dfs(ll x,ll y,ll n){
	if(tot==500)return;
	if(x==y){
		ll res=0;
		for(int i=1;i<=y;i++){
			for(int j=i+1;j<=y;j++){
				res+=dis[a[i]][a[j]];
			}
		}
		if(res*4<y*(y-1)){
			if(tot==500)return;
			ans+=y*(y-1)/2-res*2;
			tot++;
			for(int i=1;i<=y;i++)q[tot].push(a[i]);
			for(int i=1;i<=y;i++){
				for(int j=i+1;j<=y;j++){
					if(dis[a[i]][a[j]])dis[a[i]][a[j]]=dis[a[j]][a[i]]=0;
					else dis[a[i]][a[j]]=dis[a[j]][a[i]]=1;
				}
			}
		}
		return;
	}
	for(int i=1;i<=n;i++){
		if(!vis[i]){
			vis[i]=1,a[x+1]=i;
			dfs(x+1,y,n);
			vis[i]=0,a[x+1]=0;
		}
	}
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
	tot=0;
	ans=m;
	for(int i=1;i<=n;i++)vis[i]=0;
	for(int i=1;i<=p;i++)while(!q[i].empty())q[i].pop();
	for(int i=0;i<m;i++)dis[u[i]][v[i]]=dis[v[i]][u[i]]=1;
	dfs(0,k,n);
	report(ans);
	for(int i=1;i<=tot;i++){
		vector<int>anss;
		while(!q[i].empty())anss.push_back(q[i].front()),q[i].pop();
		invert(anss);
	}
}
