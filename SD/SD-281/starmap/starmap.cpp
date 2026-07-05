#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505;
int fa[N],zx[N];
vector<int> g[N],v[N];
int find(int x)
{
	if(x==fa[x]) return x;
	return fa[x]=find(fa[x]);
}
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,vector<int> u1,vector<int> v1) {
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	for(int i=1;i<=n;i++) fa[i]=i;
	for(int i=0;i<m;i++)
	{
		int u=u1[i],v=v1[i];
		g[u].push_back(v);
		g[v].push_back(u);
		u=find(u),v=find(v);
		if(u!=v) fa[u]=v;
	}
	                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   	
	report(n*(n-1)/2);
	int top=0;
	for(int i=1;i<=n;i++)
	{
		v[find(i)].push_back(i);
		if(find(i)==i) zx[++top]=i;
	}
	int num=0;
	for(int i=1;i<=top;i++)
	{
		int u=zx[i];
		for(int j=0;j<v[u].size();j++)
		{
			vector<int> sc;
			int cnt=0,x=v[u][j];
			sc.push_back(x);
			cnt++;
			for(int kk=i+1;kk<=top;kk++)
			{
				int u1=zx[kk];
				for(int l=0;l<v[kk].size();l++)
				{
					int y=v[kk][l];
					sc.push_back(y);
					cnt++;
					if(cnt==k)
					{
						num++;
						if(num==p) break;
						invert(sc);
						break;
					}
				}
				if(cnt==k) break;
			}
		}
		if(num==p) break;
	} 
}
