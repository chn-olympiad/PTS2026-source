#include<iostream>
#include<vector>
#include<cstring>
using namespace std;
#define N 5010
#define mod 998244353
int c,t,n,fac[N],inv[N],invi[N],val[N];
int f[N][N],g[N][N],tmp[N];
int siz[N],mxdep[N];
vector<int> gt[N];
void add(int &x,int y)
{
	if((x+=y)>=mod)
	 x-=mod;
}
int ksm(int a,int k)
{
	int res=1;
	while(k)
	{
		if(k&1)
		 res=1ll*res*a%mod;
		a=1ll*a*a%mod;
		k>>=1;
	}
	return res;
}
void dfs(int u,int _fa)
{
	mxdep[u]=1;
	int cnt=0;
	for(int v:gt[u])
	if(v!=_fa)
	{
		dfs(v,u);
		cnt++;
	}
	if(cnt==0)
	{
		siz[u]=1;
		f[u][1]=1;
		return;
	}
	siz[u]=0;
	g[u][0]=1;
	for(int v:gt[u])
	if(v!=_fa)
	{
		for(int i=siz[u];i>=0;i--)
		{
			for(int j=siz[v];j>=1;j--)
			{
				add(g[u][i+j],1ll*g[u][i]*f[v][j]%mod);
			}
			g[u][i]=0;
		}
		siz[u]+=siz[v];
	}
	int sum=0;
	for(int v:gt[u])
	if(v!=_fa)
	{
		for(int i=0;i<=siz[u];i++)
		 tmp[i]=g[u][i];
		int du=siz[u]-siz[v];
		int pos=0;
		for(int j=1;j<=siz[v];j++)
		if(f[v][j]!=0)
		{
			pos=j;
			break;
		}
		if(!pos)
		{
			pos=1;
//			cerr<<"not found!! "<<u<<"-->"<<v<<endl;
//			exit(114);
		}
		int inva=ksm(f[v][pos],mod-2);
		for(int i=0;i<=du;i++)
		{
			g[u][i]=1ll*g[u][i+pos]*inva%mod;
			for(int j=1;j<=siz[v];j++)
			 add(g[u][i+j],mod-1ll*g[u][i]*f[v][j]%mod);
		}
//		cerr<<"now at "<<u<<"-->"<<v<<endl;
//		cerr<<"g>>";
//		for(int i=0;i<=du;i++)
//		 cerr<<g[u][i]<<" ";
//		cerr<<endl;
		for(int i=0;i<=du;i++)
		if(g[u][i]!=0)
		{
			for(int j=1;j<=siz[v];j++)
			if(f[v][j]!=0)
			{
				int p=1ll*j*invi[i+j]%mod;
//				cerr<<"-->"<<i+1<<" "<<g[u][i]<<"*"<<f[v][j]<<"*"<<p<<"("<<j<<"/"<<i+j<<")"<<endl;
				add(f[u][j+1],1ll*g[u][i]*f[v][j]%mod*p%mod);
				add(val[v],1ll*g[u][i]*f[v][j]%mod*p%mod);
			}
		}
		add(sum,val[v]);
		for(int i=0;i<=siz[u];i++)
		 g[u][i]=tmp[i];
	}
	for(int v:gt[u])
	if(v!=_fa)
	{
		val[v]=(sum-val[v]+mod)%mod;
	}
	siz[u]++;
//	cerr<<"after #"<<u<<endl;
//	cerr<<"f>>";
//	for(int i=1;i<=siz[u];i++)
//	 cerr<<f[u][i]<<" ";
//	cerr<<endl;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	fac[0]=1;
	for(int i=1;i<N;i++)
	 fac[i]=1ll*fac[i-1]*i%mod;
	inv[N-1]=ksm(fac[N-1],mod-2);
	for(int i=N-1;i>=1;i--)
	 inv[i-1]=1ll*inv[i]*i%mod;
	for(int i=1;i<N;i++)
	 invi[i]=1ll*inv[i]*fac[i-1]%mod;
	cin>>c>>t;
	while(t--)
	{
		memset(f,0,sizeof(f));
		memset(g,0,sizeof(g));
		memset(siz,0,sizeof(siz));
		memset(mxdep,0,sizeof(mxdep));
		memset(val,0,sizeof(val));
		cin>>n;
		for(int i=1;i<=n;i++)
		 gt[i].clear();
		for(int i=1;i<=n-1;i++)
		{
			int u,v;
			cin>>u>>v;
			gt[u].push_back(v);
			gt[v].push_back(u);
		}
		dfs(1,0);
		int ans=0;
		for(int i=2;i<=n;i++)
		 add(ans,1ll*val[i]*siz[i]%mod);
		cout<<ans<<"\n";
//		exit(0);
	}
}
