#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
bool g[505][505],G[505][505];int C;vector<int>res,now,o;
void init(int c,int t){C=c;}
void work(vector<int>v){for(int x:v)for(int y:v)if(x!=y)g[x][y]^=1;invert(v);}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	res.clear(),now.clear();int ans=0;
	vector<int>dg(n+1);
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)g[i][j]=0;
	for(int i=0;i<m;i++)dg[u[i]]++,dg[v[i]]++,g[u[i]][v[i]]=1;
	if(k%2==0){
		int op=((m%2!=n*(n-1)/2%2)&&k*(k-1)/2%2==0);
		report(n*(n-1)/2-op),ans=n*(n-1)/2-op;
	}
	else{
		int cnt=0;vector<int>v;
		for(int i=1;i<=n;i++)cnt+=(dg[i]&1)==(n&1);
		for(int i=1;i<=n;i++)if((dg[i]&1)==(n&1))v.emplace_back(i);
		ans=n*(n-1)/2-cnt/2;
		if((m%2!=ans%2)&&k*(k-1)/2%2==0){
			ans--;
			if(cnt==0)ans-=2;
		}
		report(ans);
	}
	if(C>=5&&C<=7){
		vector<int>v;
		for(int i=1;i<=n;i++)if((dg[i]&1)==(n&1))v.emplace_back(i);
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)G[i][j]=G[j][i]=1;
		for(int i=0;i<v.size();i+=2)G[v[i]][v[i+1]]=G[v[i+1]][v[i]]=0;
		for(int i=1;i<=n-3;i++){
			int p=0,q=0;
			for(int j=i+1;j<=n;j++)if(!G[i][j])p=j;else q=j;
			if(!p){
				vector<int>v;
				for(int j=i+1;j<=n;j++)if(!g[i][j])v.emplace_back(j);
				for(int j=0;j<v.size();j+=2)work({i,v[j],v[j+1]});
			}
			else{
				if(g[i][p])work({i,p,q});
				vector<int>v;
				for(int j=i+1;j<=n;j++)if(!g[i][j]&&j!=p)v.emplace_back(j);
				for(int j=0;j<v.size();j+=2)work({i,v[j],v[j+1]});
			}
		}
		int cnt=g[n-2][n-1]+g[n-1][n]+g[n-2][n];if(cnt<=1)work({n-2,n-1,n});
	}
	return;
}
