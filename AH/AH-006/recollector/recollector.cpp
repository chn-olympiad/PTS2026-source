#include<bits/stdc++.h>
using namespace std;
#define fi first;
#define se second
#define pb push_back
#define eb emplace_back
#define lowbit(x) (x&-(x))
#define popcount(x) __builtin_popcount(x)
#define clr(a,n) memset(a,0,(n)<<3)
#define cpy(a,b,n) memcpy(a,b,(n)<<3)
typedef long long ll;
constexpr int N=5005,mod=998244353;
vector<int>e[N];
ll f[N][N],g[N],h[N],g2[N],inv[N],ans;
int sz[N],ht[N],son[N],n;
ll qpow(ll x,int y)
{
	ll z=1;
	while(y)
	{
		if(y&1)
			z=z*x%mod;
		x=x*x%mod,y>>=1;
	}
	return z;
}
void dfs(const int k,const int fa=0)
{
	int c=0;
	sz[k]=1,ht[k]=1;
	for(int i:e[k])
		if(i!=fa)
		{
			dfs(i,k),c=1,sz[k]+=sz[i];
			if(ht[i]+1>ht[k])
				ht[k]=ht[i]+1,son[k]=i;
		}
	if(k>1)
		ans+=sz[k];
	if(!c)
	{
		f[k][1]=1;
		return;
	}
	int u=0;
	memset(g,0,sizeof g),memset(h,0,sizeof h),g[0]=1;
	for(int i:e[k])
		if(i!=fa&&i!=son[k])
		{
			for(int l=u;l>=0;--l)
			{
				for(int j=ht[i];j>=1;--j)
					g[l+j]=(g[l+j]+g[l]*f[i][j])%mod,h[l+j]=(h[l+j]+g[l]*j%mod*sz[i]%mod*f[i][j]+h[l]*f[i][j])%mod;
				g[l]=h[l]=0;
			}
			u+=ht[i];
		}
	int i=son[k];
	for(int j=1;j<=ht[i];++j)
		for(int l=0;l<=u;++l)
		{
			f[k][j+1]=(f[k][j+1]+g[l]*f[i][j]%mod*j%mod*inv[j+l])%mod;
			//if(k==2)
			//	cerr<<"*"<<l<<":"<<g[l]<<' '<<f[i][j]<<' '<<inv[j+l]<<'\n';
		}
	for(int l=u;l>=0;--l)
	{
		for(int j=ht[i];j>=1;--j)
			g[l+j]=(g[l+j]+g[l]*f[i][j])%mod,h[l+j]=(h[l+j]+g[l]*j%mod*sz[i]%mod*f[i][j]+h[l]*f[i][j])%mod;
		g[l]=h[l]=0;
	}
	u+=ht[i];
	for(int i=1;i<=u;++i)
		ans=(ans-h[i]*inv[i])%mod;//,cerr<<"*"<<k<<':'<<' '<<i<<' '<<h[i]<<'\n';
	int v;
	for(int i:e[k])
		if(i!=son[k]&&i!=fa)
		{
			//cout<<"*"<<i<<endl;
			v=0;
			for(int j=1;j<=ht[i];++j)
				if(f[i][j])
				{
					v=j;
					break;
				}
			//cout<<"*"<<v<<' '<<u<<endl<<'\n';
			cpy(g2,g,u+1);
			for(int l=v;l<=u;++l)
			{
				g2[l-v]=g2[l]*qpow(f[i][v],mod-2)%mod,g2[l]=0;
				for(int j=v+1;j<=ht[i]&&l-v+j<=u;++j)
					g2[l-v+j]=(g2[l-v+j]-g2[l-v]*f[i][j])%mod;
			}
			//cout<<"*"<<endl;
			for(int j=1;j<=ht[i];++j)
				for(int l=0;l<=u;++l)
					f[k][j+1]=(f[k][j+1]+f[i][j]*g2[l]%mod*j%mod*inv[l+j])%mod;
			//cout<<"*"<<endl;
		}
//	cerr<<"**"<<k<<':'<<'\n';
//	for(int i=1;i<=ht[k];++i)
//		cerr<<f[k][i]<<' ';
//	cerr<<'\n';
}
void solve()
{
	int u,v;
	cin>>n;
	memset(f,0,sizeof f),ans=0;
	for(int i=1;i<=n;++i)
		e[i].clear();
	for(int i=1;i<n;++i)
		cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
	dfs(1);
	cout<<(ans%mod+mod)%mod<<'\n';
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	inv[1]=1;
	for(int i=2;i<N;++i)
		inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	int c,T;
	cin>>c>>T;
	while(T--)
		solve();
	return 0;
} 
