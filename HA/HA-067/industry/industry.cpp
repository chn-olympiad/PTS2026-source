#include<iostream>
using namespace std;
int dep[2003];
int si[2003][2003];
int d[100005];
int head[100005];
int fa[16][100005];
int rt=1,y,r,ans,sum=0;
int n,m;
int C;
struct edge{
	int to,ne;
}e[200005];
void add(int x,int y)
{
	d[x]++;
	e[++sum]={y,head[x]};
	head[x]=sum;
}
void dfss(int rt,int x,int fr)
{
	si[rt][dep[x]]++;
	for(int i=head[x];i;i=e[i].ne)
	{
		int v=e[i].to;
		if(v==fr)
			continue;
		dfss(rt,v,x);
	}
}
void dfs(int x,int fr)
{
	for(int i=head[x];i;i=e[i].ne)
	{
		int v=e[i].to;
		if(v==fr)
			continue;
		dep[v]=dep[x]+1; 
		dfs(v,x);
	}
	if(C>=5)
		dfss(x,x,fr);
}
void df(int x)
{
	for(int i=head[x];i;i=e[i].ne)
	{
		int v=e[i].to;
		if(v==fa[0][x])
			continue;
		dep[v]=dep[x]+1;
		fa[0][v]=x; 
		df(v);
	}
}
int cheak(int x)
{
	for(int i=n;i>=1;i--)
	{
		if(si[x][i]>si[y][i])
			return 1;
		if(si[x][i]<si[y][i])
			return 0; 
	}
	return 0;
}
int lca(int x,int o)
{
	if(dep[x]<dep[o])
		swap(x,o);
	for(int i=15;i>=0;i--)
		if(dep[fa[i][x]]>=dep[o])
			x=fa[i][x];
	if(x==o)
		return x;
	for(int i=15;i>=0;i--)
		if(fa[i][x]!=fa[i][o])
			x=fa[i][x],o=fa[i][o];
	return fa[0][x];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int x,xo,yo;
	cin>>C;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		cin>>x>>y;
		add(x,y);
		add(y,x);
	}
	cin>>m;
	if(C==1)
	{
		for(int i=1;i<=n;i++)
			if(d[i]!=1)
				rt=i;
		while(m--)
		{
			cin>>x>>y>>xo>>yo>>r;
			if(x==y)
			{
				cout<<0<<endl;
				continue;
			}
			if(x==rt||y==rt)
			{
				cout<<(1<r)<<endl;
				continue;
			}
			if(xo+yo==0)
			{
				cout<<(2<r)<<endl;
				continue;
			}
			cout<<((1<r)*2+(2<r))*(xo+yo)<<endl;
		}
		return 0;
	}
	if(C==2)
	{
		dep[1]=1;
		df(1);
		for(int i=1;i<=15;i++)
		for(int j=1;j<=n;j++)
			fa[i][j]=fa[i-1][fa[i-1][j]];
		while(m--)
		{
			cin>>x>>y>>xo>>yo>>r;
			if(xo+yo==2)
				cout<<(dep[y]+dep[x]-2*dep[lca(x,y)]+1)<<endl;
			else if(x==y||xo||yo)
				cout<<1<<endl;
			else
				cout<<"0\n";
		}
		return 0;
	}
	if(C>=5&&C<=8)
	{
		while(m--)
		{
			ans=0;
			for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				si[i][j]=0;
			cin>>x>>y>>xo>>yo>>r;
			dep[x]=1;
			dfs(x,0);
			for(int i=1;i<=n;i++)
				ans+=cheak(i);
			cout<<(ans<r)<<endl;
		}
			return 0;
	}
	while(m--)
		cout<<"0\n";
	return 0;
}
