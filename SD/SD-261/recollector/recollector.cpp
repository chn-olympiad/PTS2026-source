#include <bits/stdc++.h>
using ll=long long;
using namespace std;
const int N=5005,MOD=998244353;

int n;
vector<int> G[N];
int siz[N],f[N][N],invf[N],mxp[N],mn[N];
int inv[N];
int sf[2][N],ans,tmp[N],res[N];

int qpow(int a,int b)
{
	int s=1;
	while(b)
	{
		if(b&1) s=1ll*s*a%MOD;
		a=1ll*a*a%MOD;b/=2;
	}
	return s;
}

void dfs(int u,int fa)
{
	siz[u]=mxp[u]=1;int sum=0;
	for(int v:G[u]) 
	{
		if(v==fa) continue;
		dfs(v,u),siz[u]+=siz[v];
		mxp[u]=max(mxp[u],mxp[v]+1);
	}
	for(int i=0;i<=n;i++)
		sf[0][i]=sf[1][i]=0;
	sf[0][0]=1;
	if(G[u].size()==1) 
	{
		mn[u]=1;
		f[u][1]=1;
		return ;
	}
	for(int v:G[u])
	{
		if(v==fa) continue;
		for(int i=0;i<=sum;i++)
			for(int j=1;j<=mxp[v];j++)
				(sf[1][i+j]+=1ll*sf[0][i]*f[v][j]%MOD)%=MOD;
		sum+=mxp[v];
		for(int i=0;i<=sum;i++)
			sf[0][i]=sf[1][i],sf[1][i]=0;
	}
	for(int v:G[u])
	{
		if(v==fa) continue;
		for(int i=0;i<=sum;i++) tmp[i]=sf[0][i],sf[1][i]=0;
		int Inv=qpow(f[v][mn[v]],MOD-2);
		for(int i=0;i<=sum-mxp[v];i++)
		{
			sf[1][i]=(sf[1][i]+1ll*tmp[i+mn[v]]*Inv%MOD)%MOD;
			for(int j=mn[v];j<=mxp[v];j++)
				tmp[i+j]=(tmp[i+j]-1ll*sf[1][i]*f[v][j]%MOD+MOD)%MOD;
		}
		res[v]=0;
		for(int i=0;i<=sum-mxp[v];i++)
		{
			if(!sf[1][i]) continue;
			for(int j=1;j<=mxp[v];j++)
				if(f[v][j])
				{
					(res[v]+=1ll*sf[1][i]*f[v][j]%MOD*j%MOD*inv[i+j]%MOD)%=MOD;
					(f[u][j+1]+=1ll*sf[1][i]*f[v][j]%MOD*j%MOD*inv[i+j]%MOD)%=MOD;
				}
		}
		(ans+=1ll*(1-res[v]+MOD)%MOD*siz[v]%MOD)%=MOD;
	}
	for(int i=0;i<=mxp[u];i++)
		if(f[u][i]) {mn[u]=i;break;}
	return ;
}

void solve()
{
	cin>>n;ans=0;
	for(int i=1;i<=n;i++) 
		inv[i]=qpow(i,MOD-2),G[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			f[i][j]=0;
	dfs(1,0);
	cout<<ans<<'\n';
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,_;cin>>c>>_;
	while(_--) solve();
	return 0;
}
