#include "starmap.h"
#include<bits/stdc++.h>
#define N 505
using namespace std;
void init(int c, int t) {
    return;
}int d[N];
bool ok[N][N],n,m;
set<int>v[N];int g[N][N];
queue<int>q;bool vis[N];
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v){
	for(int i=1;i<=n;i++)d[i]=0,::v[i].clear();
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j)g[i][j]=1;
	for(int i=0;i<m;i++)d[u[i]]++,d[v[i]]++,g[u[i]][v[i]]=g[v[i]][u[i]]=0;
	int sum=0,o=0;
	for(int j=1;j<=n;j++)if(k%2==1){
		sum+=(n-d[j]-1)%2;
	}
	int ans=n*(n-1)/2-(sum+1)/2;
	if(((k*(k-1)/2)%2==0)&&ans%2!=m%2)ans--,m--;
	if(k%2==1&&!sum&&((k)*(k-1)/2%4==0)&&ans%4!=m%4)ans-=2;
	report(ans);
	if(k!=3)return;
	for(int i=1;i<=n;i++)d[i]=n-d[i]-1;
	for(int i=1;i<=n;i++)if(d[i]>=2)q.push(i),vis[i]=1;
	while(!q.empty()){
		int x=q.front();q.pop();vis[x]=0;
		int la=0;
		for(int i=1;i<=n;i++)if(g[x][i]){
			if(la){
				invert(vector<int>{x,i,la});
				g[i][la]=g[la][i]^=1;g[i][x]=g[x][i]^=1;g[la][x]=g[x][la]^=1;
				la=0;
			}else la=i;
		}
	}
}
