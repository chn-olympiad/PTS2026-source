#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
typedef long long ll;
vector<int> e[N];
int c,n,dep[N],f[N][21];
int vis[N];
void dfs(int x,int from)
{
	for(auto y:e[x])
	{
		if(y==from) continue;
		f[y][0]=x;dep[y]=dep[x]+1;
		dfs(y,x);
	}
}
int lca(int x,int y)
{
	if(dep[x]>dep[y]) swap(x,y);
	int b=dep[y]-dep[x],c=0;
	while(b)
	{
		if(b&1) y=f[y][c];
		b>>=1,c++;
	}
	if(x==y) return x;
	for(int i=20;i>=0;i--)
		if(f[x][i]!=f[y][i])
			x=f[x][i],y=f[y][i];
	return f[x][0];
}
int dis(int x,int y)
{
	return dep[x]+dep[y]-2*dep[lca(x,y)];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<=n-1;i++)
	{
		int x,y;scanf("%d%d",&x,&y);
		e[x].push_back(y);e[y].push_back(x);
	}
	dfs(1,-1);
	for(int j=1;j<=20;j++)
	{
		for(int i=1;i<=n;i++)
		{
			f[i][j]=f[f[i][j-1]][j-1];
		}
	}
	int mm;scanf("%d",&mm);
	while(mm--)
	{
		int s,t,ox,oy,r;scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(r==1)
		{
			if(ox&&oy) printf("%d\n",dis(s,t)+1);
			else if(ox&&!oy) printf("1\n");
			else if(!ox&&oy) printf("1\n");
			else printf("%d\n",s==t);
		}
	}
	return 0;
}