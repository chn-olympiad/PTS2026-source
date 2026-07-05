#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int maxn=500;
int a[maxn+10],nn,kk,tot;
bool bz[maxn+10][maxn+10];
vector<int>vc[maxn*maxn+10];
bool dfs(int x)
{
	int cnt=0,i,j;
	bool f=false;
	if(x==kk+1)
	{
		for(i=1;i<=kk-1;++i)
			for(j=i+1;j<=kk;++j)
				if(bz[a[i]][a[j]])
					++cnt;
		if((cnt<<1)<=(kk*(kk-1)>>1))
		{
			for(i=1;i<=kk;++i)
				for(j=1;j<=kk;++j)
					if(i!=j)
						bz[a[i]][a[j]]^=1;
			vc[++tot].clear();
			for(i=1;i<=kk;++i)
				vc[tot].push_back(a[i]);
			return true;
		}
		return false;
	}
	for(i=a[x-1]+1;i<=nn-kk+x;++i)
	{
		a[x]=i;
		if(dfs(x+1))
			f=true;
	}
	return f;
}
void init(int c,int t)
{
    return;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
    int cnt=0,i,j;
    for(i=1;i<=n;++i)
    	for(j=1;j<=n;++j)
    		bz[i][j]=0;
    for(i=0;i<=m-1;++i)
    	bz[u[i]][v[i]]=bz[v[i]][u[i]]=1;
    nn=n;
    kk=k;
    tot=0;
    while(dfs(1));
    for(i=1;i<=n-1;++i)
    	for(j=i+1;j<=n;++j)
    		if(bz[i][j])
    			++cnt;
    report(cnt);
    for(i=1;i<=tot;++i)
    	invert(vc[i]);
    return;
}
