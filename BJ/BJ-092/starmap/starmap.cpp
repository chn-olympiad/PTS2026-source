#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define ll long long 
typedef pair<int,int> PII;
const int N=10,M=2e6+1e5,K=71;
int s[K],vis[N];
bool dp[K][M];
int fm[K][M],tp[M];
struct node
{
	vector<int> a;
}b[K];
map<PII,int> mp;
int ln;
void dfs(int l,int n,int k,int h,int lp)
{
	if(l==k+1)
	{
		ln++;
		for(int i=1;i<=n;i++)
			if(vis[i]) 
			{
				b[ln].a.push_back(i);
				for(int j=i+1;j<=n;j++)
					if(vis[j])
						s[ln]|=1<<(mp[{i,j}]);
			}
		tp[s[ln]]=ln;
		return;
	}
	for(int i=lp+1;i<=n;i++)
	{
		if(!vis[i])
		{
			vis[i]=1;
			dfs(l+1,n,k,h+1,i);
			vis[i]=0;
		}
	}
}
void gf(int k,int i,int j)
{
	if(!i) return;
	int t=j^fm[i][j];
	invert(b[tp[t]].a);
	gf(k,i-1,fm[i][j]);
}
void init(int c,int t) 
{
    return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,vector<int> v) 
{
	ln=-1;
	mp.clear();
	int q=1,g=-1,st=0;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++) mp[{i,j}]=++g;
	dfs(1,n,k,0,0);
	for(int i=n;i>=n-k+1;i--) q*=i;
	for(int i=1;i<=k;i++) q/=i;
	for(int i=0;i<m;i++) st|=1<<mp[{u[i],v[i]}];
	dp[0][st]=1;
	for(int i=0;i<q;i++)
	{
		for(int j=0;j<(1<<(g+1));j++)
		{
			if(!dp[i][j]) continue;
			for(int l=0;l<q;l++)
				if(!dp[i+1][j^s[l]]) dp[i+1][j^s[l]]=1,fm[i+1][j^s[l]]=j;
		}
	}
	int mx=0,si=0,sj=0;
	for(int i=0;i<=q;i++)
	{
		for(int j=0;j<(1<<(g+1));j++)
			if(dp[i][j])
			{
				int x=j,t=0;
				while(x) t+=x&1,x/=2;
				if(t>mx) mx=t,si=i,sj=j;
			}
	}
	report(mx);
	gf(k,si,sj);
	for(int i=0;i<(1<<(g+1));i++) tp[i]=0;
	for(int i=0;i<q;i++) s[i]=0,b[i].a.clear();
	for(int i=0;i<=q;i++)
		for(int j=0;j<(1<<(g+1));j++) dp[i][j]=0,fm[i][j]=0;
}
