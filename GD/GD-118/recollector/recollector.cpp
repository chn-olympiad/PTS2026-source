#include<bits/stdc++.h>
#define file(NAME)\
	freopen(NAME".in","r",stdin);\
	freopen(NAME".out","w",stdout);
#define ll long long
#define rep(i,x,y) for(int i=x,y_=y;i<=y_;i++)
#define per(i,x,y) for(int i=y,x_=x;i>=x_;i--)
#define lian(x,y) e[++em]=y,nx[em]=ls[x],ls[x]=em
using namespace std;
const int N=5005,M=N*2,P=998244353;
int qpow(int x,int y)
{
	int Ans=1;
	for(;y;y>>=1,x=1ll*x*x%P)
		if(y&1) Ans=1ll*Ans*x%P;
	return Ans;
}
const int Rt=3,Rt_=qpow(Rt,P-2);

int n,u,v;
int inv[N];
int e[M],ls[N],nx[M],em;
int fa[N],sz[N],dis[N];
int d[N],h,sz_[N];
int dp[N],dp_[N][N],g[N][N],f[N][N],t[N][N];
int pre[N],val[N],z=0;

const int S=1e5;
int m;
struct Poly {int x[S];}F,G;
namespace POLY
{
	int d[S],o[S];
	void ntt(Poly &f,int ty)
	{
		d[0]=0;
		rep(i,1,m-1) d[i]=(d[i>>1]>>1)+(m>>1)*(i&1);
		rep(i,0,m-1) o[i]=f.x[i];
		rep(i,0,m-1) f.x[i]=o[d[i]];
		for(int i_=1,i=2;i<=m;i_=i,i<<=1)
		{
			int w0=qpow((ty==1?Rt:Rt_),(P-1)/i);
			for(int j=0;j<m;j+=i)
			{
				int w=1;
				rep(k,j,j+i_-1)
				{
					int s=1ll*w*f.x[k+i_]%P;
					f.x[k+i_]=(f.x[k]-s+P)%P;
					f.x[k]=(f.x[k]+s)%P;
					w=1ll*w*w0%P;
				}
			}
		}
		if(ty==-1)
		{
			int inv=qpow(m,P-2);
			rep(i,0,m-1) f.x[i]=1ll*f.x[i]*inv%P;
		}
	}
}
using POLY::ntt;

void upd(int &x,int y)
{
	x+=y;
	if(x>=P) x-=P;
}
void dg(int x)
{
	for(int i=ls[x];i;i=nx[i])
		if(fa[x]!=e[i]) fa[e[i]]=x,dg(e[i]);
	h=0;
	for(int i=ls[x];i;i=nx[i]) if(fa[x]!=e[i]) d[++h]=e[i];

	sz[x]=0;
	rep(i,0,n) dp[i]=0;
	dp[0]=1;
	rep(i,1,h)//dp_
	{
		sz_[i]=sz[x];
		rep(j,0,sz[x]) dp_[i][j]=dp[j];
		per(j,0,sz[x])
		{
			rep(k,1,sz[d[i]]) upd(dp[j+k],1ll*dp[j]*f[d[i]][k]%P);
			dp[j]=0;
		}
		sz[x]+=sz[d[i]];
	}

	sz[x]=0;
	rep(i,0,n) dp[i]=0;
	dp[0]=1;
	per(i,1,h)//dp & g
	{
		rep(j,0,n) g[d[i]][j]=0;

		if(sz[x]<=5||sz_[i]<=5)
		{
			rep(j,0,sz[x]) rep(k,0,sz_[i])
				upd(g[d[i]][j+k],1ll*dp[j]*dp_[i][k]%P);
		}
		else
		{
			for(m=1;m<=sz[x]+sz_[i];m<<=1);
			rep(j,0,m-1) F.x[j]=G.x[j]=0;
			rep(j,0,sz[x]) F.x[j]=dp[j];
			rep(j,0,sz_[i]) G.x[j]=dp_[i][j];
			ntt(F,1),ntt(G,1);
			rep(j,0,m-1) F.x[j]=1ll*F.x[j]*G.x[j]%P;
			ntt(F,-1);
			rep(j,0,sz[x]+sz_[i]) g[d[i]][j]=F.x[j];
		}
		

		per(j,0,sz[x])
		{
			rep(k,1,sz[d[i]]) upd(dp[j+k],1ll*dp[j]*f[d[i]][k]%P);
			dp[j]=0;
		}
		sz[x]+=sz[d[i]];
	}

	sz[x]=0;
	rep(i,1,h) sz[x]+=sz[d[i]];

	rep(i,1,h) rep(j,0,sz[d[i]])//t
	{
		t[d[i]][j]=0;
		rep(k,0,sz[x]-sz[d[i]])
			upd(t[d[i]][j],1ll*j*inv[j+k]%P*g[d[i]][k]%P);
	}

	rep(i,0,n) f[x][i]=0;
	rep(i,1,h) rep(j,1,sz[d[i]])//f
		upd(f[x][j+1],1ll*f[d[i]][j]*t[d[i]][j]%P);
	if(h==0) f[x][1]=1;

	rep(i,1,h) rep(j,0,sz[d[i]])//ans
	{
		int v=1ll*f[d[i]][j]*t[d[i]][j]%P;
		if(v) upd(pre[x],v),upd(pre[d[i]],P-v),upd(val[x],P-v);
	}
	
	sz[x]++;
}
void dfs(int x)
{
	upd(pre[x],pre[fa[x]]),upd(val[x],pre[x]),upd(z,val[x]);
	for(int i=ls[x];i;i=nx[i]) if(fa[x]!=e[i]) dfs(e[i]);
}
int main()
{
	file("recollector");
	n=5000,inv[1]=1;
	rep(i,2,n) inv[i]=1ll*inv[P%i]*(P-P/i)%P;
	int id,T;scanf("%d%d",&id,&T);
	while(T--)
	{
		scanf("%d",&n),em=0;
		rep(i,1,n) ls[i]=fa[i]=0;
		rep(i,1,n-1) scanf("%d%d",&u,&v),lian(u,v),lian(v,u);
		rep(i,1,n) val[i]=pre[i]=0;
		z=0,dg(1),dfs(1);
		printf("%d\n",z);
	}
	return 0;
}