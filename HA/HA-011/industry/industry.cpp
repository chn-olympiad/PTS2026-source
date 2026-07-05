#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define intt __int128
using namespace std;
struct node{int nex,to;}edg[200010];
int h[100010],cnt=0,root,deg[100010],n,m,vis[100010];
int ff[100010][25],f[2010][2010],d[100010];
int son[100010],siz[100010],faa[100010],zho[100010];
int sizz[2010][2010];
vector<pair<int,int> > hx[2010][2010];
void add(int u,int v)
{
	cnt++;
	edg[cnt].nex=h[u];
	edg[cnt].to=v;
	h[u]=cnt;
}
void bfs()
{
	queue<int> qq;
	qq.push(1);
	d[1]=1;
	while(qq.size())
	{
		int x=qq.front();qq.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=h[x];i;i=edg[i].nex)
		{
			int v=edg[i].to;
			if(vis[v]) continue;
			d[v]=d[x]+1;
			ff[v][0]=x;
			for(int j=1;j<=20;j++) ff[v][j]=ff[ff[v][j-1]][j-1];
			qq.push(v);
		}
	}
}
int lca(int x,int y)
{
	if(d[x]>d[y]) swap(x,y);
	for(int j=20;j>=0;j--)
	{
		if(d[ff[y][j]]>=d[x]) y=ff[y][j];
	}
	if(x==y) return x;
	for(int j=20;j>=0;j--)
	{
		if(ff[x][j]!=ff[y][j]) x=ff[x][j],y=ff[y][j];
	}
	return ff[x][0];
} 
void dfs1(int u,int fa)
{
	faa[u]=fa;int maxn=-1e9;siz[u]=1;
	for(int i=h[u];i;i=edg[i].nex)
	{
		int v=edg[i].to;
		if(v==fa) continue;
		dfs1(v,u);
		son[u]+=1;
		siz[u]+=siz[v];
		if(siz[v]>maxn) zho[u]=siz[v],maxn=siz[v];
	}
}
void dfs2(int u,int fa,int now)
{
	sizz[now][u]=1;
	for(int i=h[u];i;i=edg[i].nex)
	{
		int v=edg[i].to;
		if(v==fa) continue;
		dfs2(v,u,now);
		sizz[now][u]+=sizz[now][v];
	}
	hx[now][sizz[now][u]].push_back({sizz[now][u],u});
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);

	int C;cin>>C;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		add(u,v);add(v,u);
		deg[u]++;deg[v]++;
		if(deg[u]==n-1) root=u;
		if(deg[v]==n-1) root=v;
	}
	if(C==1||root!=0)
	{
		cin>>m;
		for(int i=1;i<=m;i++)
		{
			int s,t,op1,op2,r,ans=0;
			scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&r);
			if(s==root&&op1==0)
			{
				if(t==root) ans+=1;
				else if(op2==0) ans+=(2<=r);
				else if(op2==1) ans+=1+(2<=r);
			}
			else if(s==root&&op1==1)
			{
				if(t==root) ans+=1;
				else if(op2==0) ans+=1+(2<=r);
				else if(op2==1) ans+=2+(2<=r)*2;
			}
			else if(s!=root&&op1==0)
			{
				if(t==root&&op2==1) ans+=1;
				if(t==root) ans+=(2<=r);
				else if(op2==0) ans+=(3<=r);
				else if(op2==1) ans+=(3<=r)+(2<=r)+1;
			} 
			else if(s!=root&&op1==1)
			{
				if(t==root&&op2==1) ans+=2+(2<=r)*2;
				else if(t==root&&op2!=1) ans+=1+(2<=r);
				else if(op2==0) ans+=(3<=r)+(2<=r)+1;
				else if(op2==1) ans+=3+(3<=r)*2+(2<=r)*4;
			}
			cout<<ans<<endl;
		}
		return 0;
	}
	cin>>m;
	bfs();
	dfs1(1,-1);
	if(n<=2000)
	{
		for(int lll=1;lll<=n;lll++)
		{
			dfs2(lll,-1,lll);
			int num=1;
			for(int i=6000;i>=0;i--)
			{
				for(auto p:hx[lll][i]) f[lll][p.second]=num;
				num+=hx[lll][i].size();
			}
		}
	}
	for(int i=1;i<=m;i++)
	{
		int s,t,op1,op2,r,ans=0;
		scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&r);
		if(s==t) ans+=1;
		else if(r==1||C==2)
		{
			if(op1==1&&op2==1) ans+=d[s]+d[t]-2*d[lca(s,t)]+1;
			else if(op1==1||op2==1) ans+=1;
			else ans+=(s==t);
		}
		else if((op1==0&&op2==0&&n<=2000)||C==5||C==6||C==7||C==8) ans+=(f[s][t]<=r);
		else if((op1==0&&op2==0&&r==2)||C==3||C==4)
		{
			if(s==t) ans++;
			else if(s==1) ans+=(siz[t]==zho[s]);
			else if(son[s]==0) ans+=(t==faa[s]);
			else if(siz[1]-siz[s]>zho[s]) ans+=(t==faa[s]);
			else if(siz[1]-siz[s]==zho[s]) ans+=((t==faa[s])||(siz[t]==zho[s]&&faa[t]==s));
			else if(siz[1]-siz[s]<zho[s]) ans+=(siz[t]==zho[s]&&faa[t]==s);
		}
		cout<<ans<<endl;
	} 
	return 0;
 }

