#include<stdio.h>
#include<string.h>
#include<algorithm>
using namespace std;
typedef long long LL;
const int NR=5e3+5;
const int MOD=998244353;
LL ksm(LL a,LL b)
{
	a%=MOD;LL res=1;
	while(b)
	{
		if(b&1) res=res*a%MOD;
		b>>=1,a=a*a%MOD;
	}
	return res;
}
struct Edge
{
	int v,nxt;
}g[NR<<1];
int fte[NR],gsz;
void adde(int u,int v)
{
	g[++gsz]=(Edge){v,fte[u]};
	fte[u]=gsz;
}
int f[NR][NR];
int sz[NR];
int h[NR];
int z[NR];
int ans;
//int tmp[NR];
int zz[NR];
int inv[NR];
void dfs(int x,int fa)
{
	for(int i=fte[x];i;i=g[i].nxt)
	{
		int y=g[i].v;
		if(y==fa) continue;
		dfs(y,x);
	}
	sz[x]=1;
	z[0]=1,h[0]=0;
	h[1]=z[1]=0;
	for(int i=fte[x];i;i=g[i].nxt)
	{
		int y=g[i].v;
		if(y==fa) continue;
		for(int k=sz[x]+sz[y];k>=sz[x];--k) z[k]=0,h[k]=0;
		for(int k=sz[x]-1;k>=0;--k)
		{
			int t=h[k];
			int s=z[k];
			h[k]=0,z[k]=0;
			for(int j=sz[y];j>=1;--j)
			{
				h[j+k]=(h[j+k]+s*1ll*j%MOD*sz[y]%MOD*f[y][j]+t*1ll*f[y][j])%MOD;
				z[j+k]=(z[j+k]+s*1ll*f[y][j])%MOD;
			}
		}
		sz[x]+=sz[y];
	}
	if(sz[x]==1) f[x][1]=1;
	for(int i=fte[x];i;i=g[i].nxt)
	{
		int y=g[i].v;
		if(y==fa) continue;
		int mn=1;
		while(!f[y][mn]) ++mn;
		int ii=ksm(f[y][mn],MOD-2);
		for(int j=0;j<=sz[x]-sz[y];++j)
		{
			zz[j]=z[j+mn];
			for(int k=mn+1;k<=j+mn&&k<=sz[y];++k)
			{
				zz[j]=(zz[j]+MOD-f[y][k]*1ll*zz[j+mn-k]%MOD)%MOD;
			}
			zz[j]=zz[j]*1ll*ii%MOD;
			
			for(int k=1;k<=sz[y];++k)
			{
				f[x][k+1]=(f[x][k+1]+f[y][k]*1ll*zz[j]%MOD*inv[j+k]%MOD*k)%MOD;
			}
		}
	}
	for(int i=1;i<=sz[x];++i)
	{
		ans=(ans+1ll*h[i]*inv[i])%MOD;
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int CC,T;scanf("%d%d",&CC,&T);
	for(int i=1;i<NR;++i) inv[i]=ksm(i,MOD-2);
	while(T--)
	{
		memset(f,0,sizeof(f));
		memset(h,0,sizeof(h));
		memset(sz,0,sizeof(h));
		memset(z,0,sizeof(h));
		memset(zz,0,sizeof(h));
		memset(fte,0,sizeof(h));
		gsz=0,ans=0;
		int n;scanf("%d",&n);
		for(int i=1;i<n;++i)
		{
			int u,v;scanf("%d%d",&u,&v);
			adde(u,v),adde(v,u);
		}
		dfs(1,0);
		ans=MOD-ans;
		for(int i=2;i<=n;++i) ans=(ans+sz[i])%MOD;
		printf("%d\n",ans);
	}
	return 0;
}