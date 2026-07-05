#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
void add(int &x,int y){x+=y;if(x>=mod)x-=mod;}
void sub(int &x,int y){x-=y;if(x<0)x+=mod;}
inline int qpow(int x,int y=mod-2,int md=mod)
{
	static int ret;ret=1;
	while(y)
	{
		if(y&1) ret=ret*x%md;
		x=x*x%md;
		y>>=1;
	}
	return ret;
}
int tid;
int n,ans;
vector<int> e[5020];
int sz[5020];
int dp[5020][5020];
int tmp[5020];
int down[5020];
int inv[5020];
bool leaf[5020];
void dfs1(int x,int f)
{
	sz[x]=1;
	down[x]=1;
	leaf[x]=true;
	for(int v:e[x])
	{
		if(v==f) continue;
		leaf[x]=false;
		dfs1(v,x);
		sz[x]+=sz[v];
		down[x]=max(down[x],down[v]+1);
	}
}
void merge(int *f,int *g,int F,int G,int *dest)
{
	static int tmp[5020];
	for(int i=0;i<=F+G;i++) tmp[i]=0;
	for(int i=0;i<=F;i++) for(int j=0;j<=G;j++) add(tmp[i+j],f[i]*g[j]%mod);
	for(int i=0;i<=F+G;i++) dest[i]=tmp[i];
}
void split(int *f,int *g,int F,int G,int *dest)
{
	int inv=qpow(g[G]);
	static int tmp[5020];
	for(int i=F-G;i>=0;i--)
	{
		tmp[i]=f[i+G]*inv%mod;
		for(int j=i+G;j>=i;j--) sub(f[j],tmp[i]*g[j-i]%mod);
	}
	for(int i=0;i<=F-G;i++) dest[i]=tmp[i];
}
void dfs2(int x,int f)
{
	//~ printf("dfs2(%lld,%lld)\n",x,f);
	memset(dp[x],0,sizeof(dp[x]));
	if(leaf[x])
	{
		dp[x][1]=1;
		return;
	}
	for(int v:e[x]) if(v!=f) dfs2(v,x);
	memset(tmp,0,sizeof(tmp));
	tmp[0]=1;
	int sum=0;
	for(int v:e[x])
	{
		if(v==f) continue;
		merge(tmp,dp[v],sum,down[v],tmp);
		sum+=down[v];
	}
	for(int v:e[x])
	{
		if(v==f) continue;
		split(tmp,dp[v],sum,down[v],tmp);
		for(int i=0;i<=down[v];i++) for(int j=0;j<=sum-down[v];j++) add(dp[x][i+1],tmp[j]*dp[v][i]%mod*i%mod*inv[i+j]%mod);
		merge(tmp,dp[v],sum-down[v],down[v],tmp);
	}
	//~ for(int i=1;i<=down[x];i++) printf("dp[%lld][%lld]=%lld\n",x,i,dp[x][i]);
	static int tmpans[2][5020];
	static int tmp1[5020],tmp2[5020];
	memset(tmpans,0,sizeof(tmpans));
	tmpans[0][0]=1;sum=0;
	for(int v:e[x])
	{
		if(v==f) continue;
		for(int i=0;i<=down[v];i++) tmp1[i]=dp[v][i]*sz[v]*i%mod;
		merge(tmpans[0],tmp1,sum,down[v],tmp2);
		merge(tmpans[0],dp[v],sum,down[v],tmpans[0]);
		merge(tmpans[1],dp[v],sum,down[v],tmpans[1]);
		sum+=down[v];
		for(int i=0;i<=sum;i++) add(tmpans[1][i],tmp2[i]);
	}
	add(ans,sz[x]-1);
	for(int i=0;i<=sum;i++) sub(ans,tmpans[1][i]*inv[i]%mod);
}
int solve()
{
	cin>>n;ans=0;
	inv[1]=1;for(int i=2;i<=n;i++) inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1,x,y;i<n;i++)
	{
		scanf("%lld%lld",&x,&y);
		e[x].push_back(y);
		e[y].push_back(x);
	}
	dfs1(1,0);
	dfs2(1,0);
	return ans;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int t;
	cin>>tid>>t;
	while(t--) printf("%lld\n",solve());
}
