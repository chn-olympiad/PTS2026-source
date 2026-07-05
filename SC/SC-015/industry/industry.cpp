#include<bits/stdc++.h>
using namespace std;
const int N=2005,M=3e5+5;
int n;
int sml[N][N];
vector<int> e[N],hav[N];
int read()
{
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
int cmp(int u,int v)
{
	if(sml[u][v]) return sml[u][v];//-1 为 u<v ;   1 为 u>v ; 2 为 u=v 
	if(sml[v][u])
	{
		if(sml[v][u]==2) sml[u][v]=2;
		else sml[u][v]=-sml[v][u];
		return sml[u][v];
	}
	if(u==v) return sml[u][v]=2;
	int m=min(hav[u].size(),hav[v].size());
	for(int i=0;i<m;i++)
	{
		int w=cmp(hav[u][i],hav[v][i]);
		if(w!=2) return sml[u][v]=w;
	}
	if(hav[u].size()==hav[v].size()) return sml[u][v]=2;
	if(hav[u].size()>hav[v].size()) return sml[u][v]=1;
	return sml[u][v]=-1;
}
void put(int u,int fa,int rt)
{
	hav[rt].push_back(u);
	for(auto v:e[u])
	{
		if(v==fa) continue;
		put(v,u,rt);
	}
}
void dfs(int u,int fa)
{
	for(auto v:e[u])
	{
		if(v==fa) continue;
		dfs(v,u);
	}
	for(auto v:e[u])
	{
		if(v==fa) continue;
		put(v,u,u);
	}
	for(int i=0;i<hav[u].size();i++)
	{
		for(int j=0;j<hav[u].size()-1;j++) if(cmp(hav[u][j],hav[u][j+1])==-1) swap(hav[u][j],hav[u][j+1]);
	}
}
int p[M][21],d[M];
void presolve(int u,int fa)
{
	d[u]=d[fa]+1;
	p[u][0]=fa;
	for(int i=1;(1<<i)<=d[u];i++) p[u][i]=p[p[u][i-1]][i-1];
	for(auto v:e[u])
	{
		if(v==fa) continue;
		presolve(v,u);
	}
}
int lca(int u,int v)
{
	if(d[u]>d[v]) swap(u,v);
	for(int i=20;i>=0;i--) if(d[v]-(1<<i)>=d[u]) v=p[v][i];
	if(u==v) return u;
	for(int i=20;i>=0;i--) if(p[u][i]!=p[v][i]) u=p[u][i],v=p[v][i];
	return p[u][0];
}
int dis(int u,int v)
{
	int l=lca(u,v);
	return d[u]+d[v]-2*d[l]+1;
}
void solve1()
{
	presolve(1,0);
	int q=read();
	while(q--)
	{
		int u=read(),v=read(),o1=read(),o2=read(),r=read();
		int len=dis(u,v),ans=-1;
		if(o1&&o2)
		{
			ans=len;
		}
		else if(o1&&!o2)
		{
			ans=1;
		}
		else if(!o1&&o2)
		{
			ans=1;
		}
		else if(!o1&&!o2)
		{
			ans=(u==v);
		}
		printf("%d\n",ans);
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
//	system("fc industry.out industry11.ans");
	int ID=read();
	n=read();
	for(int i=1;i<n;i++)
	{
		int u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(ID==2) return solve1(),0; 
	int q=read();
	while(q--)
	{
		for(int i=1;i<=n;i++) hav[i].clear();
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=n;j++) sml[i][j]=0;
		}
		
		int rt=read(),v=read(),o1=read(),o2=read(),r=read();
		dfs(rt,0);
		int num=1;
		for(int j=1;j<=n;j++) if(j!=v&&cmp(j,v)==1) num++;
		printf("%d\n",num<=r);
	}
	return 0;
}
