#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,f[N];
int go[N][21],x[N],y[N],lj[N],lj1[N],dep[N];
vector<int> g[N];
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1;
	go[u][0]=fa;	
	f[u]=fa;
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa) continue;
		dfs(v,u);
	}
}
int lca(int u,int v)
{
	if(dep[u]<dep[v]) swap(u,v);
	int jp=dep[u]-dep[v];
	for(int i=20;i>=0;i--)
		if(jp>=(1<<i)) jp-=(1<<i),u=go[u][i];
	if(u==v) return v;
	for(int i=20;i>=0;i--)
		if(go[u][i]!=go[v][i]) u=go[u][i],v=go[v][i];
	return go[u][0];
}
int siz[N],sum[N];
void dfs1(int u,int fa)
{
	siz[u]=1;
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa) continue;
		dfs1(v,u);
		siz[u]+=siz[v];
	}
	if(g[u].size()==1&&g[u][0]==fa) sum[u]=siz[u];
	else sum[u]=siz[u]-1;
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa) continue;
		sum[u]+=sum[v];
	}
}
bool cmp(int x,int y)
{
	return x>y;
}
int ff(int x,int y)
{
	dfs1(x,0);
	int num=0;
	for(int i=1;i<=n;i++) 
		if(sum[i]>sum[y]) num++; 
	return num+1;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	for(int i=1;i<=20;i++)
		for(int j=1;j<=n;j++)
			go[j][i]=go[go[j][i-1]][i-1];
	cin>>m;
	while(m--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int top=0,top1=0,now=s,l=lca(s,t);
		while(1)
		{
			lj[++top]=now;
			if(now==l) break;
			now=f[now];
		}
		now=t;
		while(1)
		{
			if(now==l) break;
			lj1[++top1]=now;
			now=f[now];	
		}
		for(int i=top1;i>=1;i--) lj[++top]=lj1[i];
		int lenx=0,leny=0;
		if(ox==0) x[++lenx]=s;
		else if(ox==1)
			for(int i=1;i<=top;i++) x[++lenx]=lj[i];
		if(oy==0) y[++leny]=t;
		else if(oy==1)
			for(int i=1;i<=top;i++) y[++leny]=lj[i];
		long long cnt=0;
		for(int i=1;i<=lenx;i++)
			for(int j=1;j<=leny;j++)
			{
				int num=ff(x[i],y[j]);
				if(num<=r) cnt++;
			}
		cout<<cnt<<endl;
	}
	return 0;
}


