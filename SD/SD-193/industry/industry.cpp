#include<bits/stdc++.h>
using namespace std;
int n;
vector<int> g[2005];
int f[2005][2005],son[2005],t[2005],s[2005][2005];
void dfs(int u,int fa,int x)
{
	for(int v:g[u])
	{
		if(v==fa)
			continue;
		son[u]=1;
		dfs(v,u,x);
		f[x][u]=max(f[x][u],f[x][v]+1);
		t[x]=max(t[x],f[x][u]);
	}
	if(!son[u])
		f[x][u]=1,t[x]=max(t[x],f[x][u]);
	s[x][f[x][u]]++;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u); 
	}
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++)
			son[j]=0;
		dfs(i,0,i);
		for(int j=t[i];j>=1;j--)
			s[i][j]+=s[i][j+1];
	}
	int m;
	cin>>m;
//	cout<<t[13]<<"\n";
	while(m--)
	{
		int w,q,oi,ou,r;
		cin>>w>>q>>oi>>ou>>r;
		if(s[w][f[w][q]+1]+1<=r)
			cout<<1<<"\n";
		else
			cout<<0<<"\n"; 
	}
	return 0;
}
