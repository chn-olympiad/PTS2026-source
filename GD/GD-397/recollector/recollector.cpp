#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int N=505,mod=998244353;
int c,t,n,sz[N],cd[N],to[N<<1],nxt[N<<1],head[N],tot=1,f[N][N][N],g[N][N],ans;//f:ans g:长为j的概率 
void add(int x,int y){to[tot]=y,nxt[tot]=head[x],head[x]=tot++;}
int qpow(int ai,int bi)
{
	int s=1;
	while(bi)
	{
		if(bi&1) s=s*ai%mod;
		ai=ai*ai%mod;
		bi>>=1;
	}
	return s;
}
//void dfs(int x,int fa)
//{
//	g[x][1]=sz[x]=1; 
//	int cnt=0;
//	for(int i=head[x];i;i=nxt[i])
//	{
//		int y=to[i];
//		if(y==fa) continue;
//		cnt++;
//	}
//	for(int i=head[x];i;i=nxt[i])
//	{
//		int y=to[i];
//		if(y==fa) continue;
//		dfs(y,x);
//		for(int j=sz[x];j>=1;j--)
//			for(int k=sz[y];k>=1;k--)
//			{
//				f[x][k+1][j+k]=(f[x][k+1][j]*j%mod*qpow(j+k,mod-2)%mod+(cnt-1)*g[y][k]%mod*k%mod*qpow(j+k,mod-2)%mod+f[y][k])%mod;
//				g[x][k+1]
//			}
//	}
//}
bool zt[N];
int sum2(int x,int fa)
{
	cd[x]=1;
	int sum=0,sumx=0,res=1,pd=0;
	for(int i=head[x];i;i=nxt[i])
	{
		int y=to[i];
		if(y==fa) continue;
		pd=1;
		int u=sum2(y,x);
		if(!u) return 0;
		res=res*u%mod;
		if(zt[y])
		{
			if(sumx) return 0;
			cd[x]=cd[y]+1;
			sumx=cd[y]; 
		}
		sum+=cd[y];
	}
	if(pd) res=res*sumx%mod*qpow(sum,mod-2)%mod;
//	cout<<x<<' '<<res<<endl;
	return res;
}
int sum1(int x,int fa)
{
	sz[x]=1;
	int res=0;
	for(int i=head[x];i;i=nxt[i])
	{
		int y=to[i];
		if(y==fa) continue;
		res+=sum1(y,x),sz[x]+=sz[y];
	}
	if(!zt[x]) res+=sz[x];
	return res;
}
void dfs2(int x)
{
	if(x>n)
	{
		int u=sum1(1,0)*sum2(1,0)%mod;
		ans=(ans+u)%mod;
		return;
	}
	zt[x]=1,dfs2(x+1);
	zt[x]=0,dfs2(x+1);
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--)
	{
		memset(f,0,sizeof f),memset(head,0,sizeof head),tot=1;
		scanf("%lld",&n);
		for(int i=1,ai,bi;i<n;i++) scanf("%lld%lld",&ai,&bi),add(ai,bi),add(bi,ai);
		if(c>=6&&c<=7){puts("0");continue;}
		if(c<=5)
		{
			ans=0,dfs2(2);
			printf("%lld\n",ans);
		}
//		dfs(1,0);
	}
	return 0;
 } 
