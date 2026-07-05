#include<bits/stdc++.h>
using namespace std;
#define ll long long

const int N = 5e3 + 10;
const int mod = 998244353;

int n,f[N][N],mxd[N],inv[N<<1],ans,h[N][N][2],siz[N],sz[N];
vector<int>p[N];

int fpow(int a,int b)
{
	int ret=1;
	while(b)
	{
		if(b&1)ret=1ll*ret*a%mod;
		a=1ll*a*a%mod;
		b>>=1;
	}
	return ret;
}
void pls(int &a,ll b){a=(a+b);if(a>=mod)a-=mod;}
struct pack
{
	int sz,a[N];
	void ins(int x,int f[])
	{
		sz+=x;
		for(int i=sz;i>=0;i--)
		{
			a[i]=0;
			for(int j=1;j<=min(x,i);j++)
				pls(a[i],1ll*a[i-j]*f[j]%mod);
		}
	}
	void del(int x,int f[])
	{
		int z=0;
		for(int j=1;j<=x;j++)
			if(f[j]>0){z=j;break;}
		int k=fpow(f[z],mod-2);
		for(int i=z;i<=sz;i++)
		{
			a[i-z]=a[i];
			for(int j=z+1;j<=min(x,i);j++)
				pls(a[i-z],mod-1ll*a[i-j]*f[j]%mod);
			a[i-z]=1ll*a[i-z]*k%mod;
		}
		sz-=x;
	}
	int w(int x){return a[x];}
}g[N];
void dfs(int u,int fa)
{
	g[u].a[0]=h[u][0][0]=1;
	mxd[u]=sz[u]=1;
	siz[u]=0;
	if(p[u].size()==1&&u!=1)
	{
		f[u][1]=1;
		return ;
	}
	for(auto v : p[u])
	{
		if(v==fa) continue;
		dfs(v,u);
		g[u].ins(mxd[v],f[v]);
		siz[u]+=mxd[v];
//		if(siz[u]>n) cout<<"------------\n";
		for(int i=siz[u];i>=0;i--)
		{
			h[u][i][0]=h[u][i][1]=0;
			for(int j=1;j<=min(i,mxd[v]);j++)
				pls(h[u][i][0],1ll*h[u][i-j][0]*f[v][j]%mod),
				pls(h[u][i][1],1ll*h[u][i-j][1]*f[v][j]%mod),
				pls(h[u][i][1],1ll*h[u][i-j][0]*f[v][j]%mod*j%mod*sz[v]%mod);
		}
		mxd[u]=max(mxd[u],mxd[v]+1);
		sz[u]+=sz[v];
	}
//	cout<<u<<" "<<g[u].sz<<"---------\n";//cout<<u<<" "<<v<<"\n";
//		for(int i=0;i<=siz[u];i++)
//			cout<<h[u][i][1]<<" ";cout<<"\n";
	for(auto v : p[u])
	{
		if(v==fa) continue;
		g[u].del(mxd[v],f[v]);
//		cout<<u<<" "<<v<<" "<<g[u].sz<<" "<<mxd[v]<<"\n";
//		for(int i=1;i<=g[u].sz;i++) cout<<g[u].w(i)<<" ";
//		cout<<"\n";
		for(int x=1;x<=mxd[v];x++)
		{
			int mul=0;
			for(int y=0;y<=g[u].sz;y++)
				pls(mul,1ll*g[u].w(y)*inv[x+y]%mod);
//			cout<<mul*f[v][x]*x<<"\n";
			pls(f[u][x+1],1ll*mul*f[v][x]%mod*x%mod);
		}
		g[u].ins(mxd[v],f[v]);
	}
//	cout<<u<<"\n";	for(int i=1;i<=mxd[u];i++)
//		cout<<f[u][i]<<" ";cout<<"\n";
	for(int i=1;i<=siz[u];i++)
		pls(ans,1ll*h[u][i][1]*inv[i]%mod);
}

void solve()
{
	cin>>n;//cout<<(1ll-898419918+mod)%mod;
	inv[0]=1;
	for(int i=1;i<=n;i++) inv[i]=fpow(i,mod-2);
//	for(int i=1;i<=10;i++) cout<<inv[i]<<"\n";
	for(int i=1;i<=n;i++) p[i].clear();
	for(int i=1;i<=n;i++) for(int j=0;j<=n;j++)
		f[i][j]=h[i][j][0]=h[i][j][1]=0;
//	memset(h,0,sizeof h);
	for(int i=1;i<=n;i++) 
		memset(g[i].a,0,sizeof g[i].a),g[i].sz=0;
	for(int i=1,u,v;i<n;i++)
	{
		cin>>u>>v;
		p[u].push_back(v);
		p[v].push_back(u);
	}
	ans=0;
	dfs(1,0);
	ans=(mod-ans)%mod;
	for(int i=1;i<=n;i++) pls(ans,(sz[i]-1ll+mod)%mod);
	cout<<ans<<"\n";
	return ;
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
