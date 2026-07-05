#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int h[N],ne[N<<1],v[N<<1],sz[N],d[N],f[N][30],k,e,cnt;
void add(int x,int y)
{
	v[++k]=y;
	ne[k]=h[x];
	h[x]=k;
}
void dfs(int x,int fa)
{
	sz[x]=1;
	for(int i=h[x];i;i=ne[i])
	{
		int y=v[i];
		if(y==fa)
			continue;
		dfs(y,x);
		sz[x]+=sz[y];
	}
}
void dfs2(int x,int fa)
{
	if(sz[x]>e)
		cnt++;
	for(int i=h[x];i;i=ne[i])
	{
		int y=v[i];
		if(y==fa)
			continue;
		dfs2(y,x);
	}
}
void dfs3(int x,int fa)
{
	d[x]=d[fa]+1;
	f[x][0]=fa;
	for(int i=1;i<=20;i++)
		f[x][i]=f[f[x][i-1]][i-1];
	for(int i=h[x];i;i=ne[i])
	{
		int y=v[i];
		if(y==fa)
			continue;
		dfs3(y,x);
	}
}
int LCA(int x,int y)
{
	if(d[x]>d[y])
		swap(x,y);
	for(int i=20;i>=0;i--)
	{
		if((d[y]-(1<<i))>=d[x])
			y=f[y][i];
	}
	if(x==y)
		return x;
	for(int i=20;i>=0;i--)
	{
		if(f[x][i]!=f[y][i])
		{
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
int dis(int x,int y)
{
	int lca=LCA(x,y);
	return d[x]-d[lca]+d[y]-d[lca]+1;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c,n,i,x,y,m,s,t,r,tp,l1,l2;
	cin>>c>>n;
	for(i=1;i<n;i++)
	{
		cin>>x>>y;
		add(x,y);
		add(y,x);
		if(c==1&&i==1)
		{
			l1=x;
			l2=y;
		}
		else if(c==1&&i==2)
		{
			if(x==l1||y==l1)
				tp=l1;
			else
				tp=l2;
		}
	}
	if(c==2)
		dfs3(1,0);
	cin>>m;
	for(i=1;i<=m;i++)
	{
		cin>>s>>t>>x>>y>>r;
		if(s==t)
			cout<<1<<'\n';
		else if(c==1)
		{
			if(s==tp||t==tp)
			{
				if(x==0&&y==0)
				{
					if(r==1)
						cout<<0<<'\n';
					else
						cout<<1<<'\n';
				}
				else if(x==0||y==0)
				{
					if(r==1)
						cout<<1<<'\n';
					else
						cout<<2<<'\n';
				}
				else
				{
					if(r==1)
						cout<<2<<'\n';
					else
						cout<<4<<'\n';
				}
			}
			else
			{
				if(x==0&&y==0)
				{
					if(r<=2)
						cout<<0<<'\n';
					else
						cout<<1<<'\n';
				}
				else if(x==0||y==0)
				{
					if(r==1)
						cout<<1<<'\n';
					else if(r==2)
						cout<<2<<'\n';
					else
						cout<<3<<'\n';
				}
				else
				{
					if(r==1)
						cout<<3<<'\n';
					else if(r==2)
						cout<<7<<'\n';
					else
						cout<<9<<'\n';
				}
			}
		}
		else if(c==2)
		{
			if(x==0&&y==0)
				cout<<(s==t)<<'\n';
			else if(x==0||y==0)
				cout<<1<<'\n';
			else
				cout<<dis(s,t)<<'\n';
		}
		else
		{
			dfs(s,0);
			e=sz[t];
			cnt=0;
			dfs2(s,0);
			if(cnt<r)
				cout<<1<<'\n';
			else
				cout<<0<<'\n';
		}
	}
	return 0;
}
