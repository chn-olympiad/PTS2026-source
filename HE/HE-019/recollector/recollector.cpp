#include<bits/stdc++.h>
using namespace std;
const int N=5005,md=998244353;
void inline add(int &x,int y)
{
	x+=y-(x+y>=md?md:0);
}
void inline del(int &x,int y)
{
	x-=y-(x<y?md:0);
}
struct edge{
	int to,next;
}g[N*2];
int head[N],n,sz[N],num,son[N],mx[N],siz[N],f[N][N],f1[N][N],tmp[N],inv[N];
void addd(int u,int v)
{
	num++;
	g[num].to=v;
	g[num].next=head[u];
	head[u]=num;
}
void dfs(int u,int fa)
{
	mx[u]=sz[u]=1;
	son[u]=0;
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa) continue;
		dfs(v,u);
		mx[u]=max(mx[u],mx[v]+1);
		if(mx[v]>mx[son[u]]) son[u]=v;
		sz[u]+=sz[v];
	}
}
int ans=0;
int ks(int a,int b)
{
	int res=1;
	while(b)
	{
		if(b&1) res=1ll*res*a%md;
		a=1ll*a*a%md;
		b>>=1;
	}
	return res;
}
void dfs1(int u,int fa)
{
	siz[u]=0;
	if(son[u]==0)
	{
		f[u][1]=1;
		return;
	}
	f1[u][0]=1;
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa||v==son[u]) continue;
		dfs1(v,u);
		for(int j=0;j<=siz[u]+mx[v];j++) tmp[j]=0;
		for(int j=0;j<=siz[u];j++)
		{
			for(int k=0;k<=mx[v];k++)
				add(tmp[j+k],1ll*f1[u][j]*f[v][k]%md);
		}
		siz[u]+=mx[v];
		for(int j=0;j<=siz[u];j++)
			f1[u][j]=tmp[j];
	}
	dfs1(son[u],u);
	int v=son[u];
	for(int j=0;j<=siz[u]+mx[v];j++) tmp[j]=0;
//	if(u==4)
//	{
//		cout<<"?"<<u<<' '<<son[u]<<endl;
//	}
	for(int j=0;j<=siz[u];j++)
	{
		for(int k=0;k<=mx[v];k++)
		{
			add(f[u][k+1],1ll*inv[j+k]*k%md*f1[u][j]%md*f[v][k]%md);
			add(ans,1ll*sz[v]*j%md*inv[j+k]%md*f1[u][j]%md*f[v][k]%md);
			add(tmp[j+k],1ll*f1[u][j]*f[v][k]%md);
		}
	}
//	cout<<"?"<<u<<endl;
	siz[u]+=mx[v];
	
	for(int j=0;j<=siz[u];j++) f1[u][j]=tmp[j];
//	for(int i=0;i<=siz[u];i++)
//		cout<<f1[u][i]<<' ';
	for(int i=head[u];i;i=g[i].next)
	{
		int v=g[i].to;
		if(v==fa||v==son[u]) continue;
		int d=0;
		for(int j=0;j<=mx[v];j++)
		{
			if(f[v][j])
			{
				d=j;
				break;
			}	
		}
		int Inv=ks(f[v][d],md-2);
//		for(int j=0;j<=d;j++) tmp[j]=0;
		tmp[0]=0;
		for(int j=d+1;j<=siz[u];j++)
		{
			tmp[j-d]=f1[u][j];
			for(int k=1;k<=min(j-d,mx[v]-d);k++)
				del(tmp[j-d],1ll*f[v][d+k]*tmp[j-d-k]%md);
			tmp[j-d]=1ll*tmp[j-d]*Inv%md;
		}
//		if(u==4)
//		{
//			cout<<"?"<<u<<' '<<v<<' '<<d<<endl;
//			for(int j=0;j<=siz[u]-mx[v];j++)
//				cout<<tmp[j]<<' ';
//			cout<<endl;
//			cout<<f1[u][8]<<' '<<f1[u][9]<<endl;
//		}
		for(int j=1;j<=siz[u]-mx[v];j++)
		{
			for(int k=1;k<=mx[v];k++)
			{
				add(f[u][k+1],1ll*tmp[j]*f[v][k]%md*inv[j+k]%md*k%md);
				add(ans,1ll*tmp[j]*f[v][k]%md*inv[j+k]%md*sz[v]%md*j%md);
			}
		}
	}
//	cout<<":"<<u<<' '<<ans<<' '<<son[u]<<endl;
//	for(int i=0;i<=mx[u];i++)
//		cout<<f[u][i]<<' '<<f1[u][i]<<endl;
//	cout<<endl;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	freopen("1.txt","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	inv[1]=1;
	for(int i=2;i<=5000;i++) inv[i]=1ll*inv[md%i]*(md-md/i)%md;
	int _,T;
	cin>>_>>T;
	while(T--)
	{
		cin>>n;
		int u,v;
		num=0;
		ans=0;
		for(int i=1;i<=n;i++)
		{
			head[i]=son[i]=0;
			for(int j=0;j<=siz[i]+1;j++)
				f[i][j]=f1[i][j]=0;
		}
		for(int i=1;i<n;i++)
		{
			cin>>u>>v;
			addd(u,v),addd(v,u);
		}
		dfs(1,0);
		dfs1(1,0);
//		for(int i=1;i<=n;i++)
//		{
//			cout<<":"<<i<<endl;
//			for(int j=1;j<=n;j++)
//				cout<<f[i][j]<<' ';
//			cout<<endl;
//		}
//		for(int i=1;i<=n;i++)
//		{
//			cout<<":"<<i<<endl;
//			for(int j=1;j<=n;j++)
//				cout<<f1[i][j]<<' ';
//			cout<<endl;
//		}
		cout<<ans<<'\n';
	}
}
