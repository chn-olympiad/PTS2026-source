#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int C;
void init(int c,int t)
{
	C=c;
}
#define vi vector<int>
#define N 510
bool g[N][N];
int deg[N];
vector<vi>Ans;
void add(int x,int y,int z){Ans.push_back({x,y,z});}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
void starrail(int n,int m,int k,int p,vi u,vi v)
{
	int ans=0;
	Ans.clear();
	for(int i=0;i<=n;i++)deg[i]=0;
	for(int i=1;i<=n;i++)for(int j=1;j<i;j++)g[i][j]=g[j][i]=1,deg[i]++,deg[j]++,ans++;
	for(int i=0;i<m;i++)g[u[i]][v[i]]=g[v[i]][u[i]]=0,deg[u[i]]--,deg[v[i]]--,ans--;
	while(p--)
	{
		int fl=0;
		for(int i=1;i<=n;i++) if(deg[i]>=2) {fl=i;break;}
		if(!fl) break;
		int x=0,y=0;
		for(int i=1;i<=n;i++) if(i!=fl&&g[fl][i])
		{
			if(!x) x=i,g[fl][i]=g[i][fl]=0,deg[i]--,deg[fl]--,ans--;
			else if(!y) y=i,g[fl][i]=g[i][fl]=0,deg[i]--,deg[fl]--,ans--;
			if(y)break;
		}
		if(g[x][y]) g[x][y]=g[y][x]=0,deg[x]--,deg[y]--,ans--;
		else g[x][y]=g[y][x]=1,deg[x]++,deg[y]++,ans++;
		assert(x!=y&&y!=fl&&x!=fl);
		add(x,fl,y);
	}
	report(n*(n-1)/2-ans);
	for(auto i:Ans)invert(i);
}
void starmap(int n,int m,int k,int p,vi u,vi v)
{
	if(k==3) return starrail(n,m,k,p,u,v);
}
