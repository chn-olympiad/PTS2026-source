#include <bits/stdc++.h>
using namespace std;
const int N=5050,M=10010,mod=998244353,inf=0x3f3f3f3f;
int c,t,n,idx[M],nxt[M],head[N],tot=0,sz[N],depth[N],mi[N];
long long dp[N][N],dis[N][N],ans[N][N],q[N];
void read(int &x)
{
	int cnt=0;
	char c=getchar();
	while (c<'0' || c>'9') c=getchar();
	while ('0'<=c && c<='9') cnt=(cnt<<1)+(cnt<<3)+c-'0',c=getchar();
	x=cnt;
}
long long qpow(int x,int y)
{
	long long ans=1,cnt=x;
	while (y)
	{
		if (y%2) ans=ans*cnt%mod;
		cnt=cnt*cnt%mod;
		y/=2;
	}
	return ans;
}
void add(int x,int y)
{
	idx[++tot]=y;
	nxt[tot]=head[x];
	head[x]=tot;
} 
void dfs(int now,int fa)
{
	int f=0,cnt=0;
	dis[now][0]=1,depth[now]=1;
	for (int i=head[now];i;i=nxt[i])
	{
		int y=idx[i];
		if (y==fa) continue;
		dfs(y,now);
		sz[now]+=depth[y],depth[now]=max(depth[now],depth[y]+1),f+=mi[y],mi[now]=min(mi[now],mi[y]+1);
		cnt++;
	}
	if (!f) dp[now][1]=1,mi[now]=depth[now]=1;
	else if (cnt==1)
	{
		int y=idx[head[now]];
		for (int i=depth[y];i>=mi[y];i--)
		{
			for (int j=f-mi[y];j<=sz[now]-depth[y];j++)
			{
				dp[now][i+1]=dp[y][i];
			}
		}
	}
	else
	{
		for (int w=head[now];w;w=nxt[w])
		{
			int y=idx[w];
			if (y==fa) continue;
			for (int i=1;i<=sz[now];i++) dis[now][i]=0;
			sz[now]=f=0;
			for (int u=head[now];u;u=nxt[u])
			{
				int v=idx[u];
				if (v==fa || v==y) continue;
				sz[now]+=depth[v],f+=mi[v];
				for (int k=1;k<=sz[now];k++) q[k]=0;
				for (int k=sz[now];k>=f;k--)
				{
					for (int j=min(k,depth[v]);j>=mi[v];j--)
					{
						q[k]=(q[k]+dis[now][k-j]*dp[v][j]%mod)%mod;
					}
				}
				for (int k=1;k<=sz[now];k++) dis[now][k]=q[k];
			}
			sz[now]+=depth[y],f+=mi[y];
			for (int i=depth[y];i>=mi[y];i--)
			{
				for (int j=f-mi[y];j<=sz[now]-depth[y];j++)
				{
					dp[now][i+1]=(dp[now][i+1]+dp[y][i]*i%mod*qpow(i+j,mod-2)%mod*dis[now][j]%mod)%mod;
//					cout<<dp[y][i]*i%mod*qpow(i+j,mod-2)%mod*dis[now][j]%mod<<" "<<now<<" "<<y<<" "<<i<<" "<<j<<" "<<endl;
				}
			}
		}
	}
}
void dfs1(int now,int fa,int cnt)
{
	if (now==1) ans[now][0]=1;
	int f=0;
	for (int w=head[now];w;w=nxt[w])
	{
		int y=idx[w];
		if (y==fa) continue;
		long long qcnt=0;
		for (int i=1;i<=sz[now];i++) dis[now][i]=0;
		sz[now]=f=0;
		for (int u=head[now];u;u=nxt[u])
		{
			int v=idx[u];
			if (v==fa || v==y) continue;
			sz[now]+=depth[v],f+=mi[v];
			for (int k=1;k<=sz[now];k++) q[k]=0;
			for (int k=sz[now];k>=f;k--)
			{
				for (int j=min(k,depth[v]);j>=mi[v];j--)
				{
					q[k]=(q[k]+dis[now][k-j]*dp[v][j]%mod)%mod;
				}
			}
			for (int k=1;k<=sz[now];k++) dis[now][k]=q[k];
		}
		sz[now]+=depth[y],f+=mi[y];
		for (int i=depth[y];i>=mi[y];i--)
		{
			for (int j=f-mi[y];j<=sz[now]-depth[y];j++)
			{
				qcnt=(qcnt+dp[y][i]*i%mod*qpow(i+j,mod-2)%mod*dis[now][j]%mod)%mod;
			}
		}
		for (int i=0;i<=cnt;i++) ans[y][i]=(ans[y][i]+ans[now][i]*qcnt%mod)%mod,ans[y][i+1]=(ans[y][i+1]+ans[now][i]*(mod-qcnt)%mod)%mod;
		dfs1(y,now,cnt+1);
	}
}
void init()
{
	for (int i=1;i<=n;i++)
	{
		head[i]=0,mi[i]=inf;
		for (int j=0;j<=n;j++) dp[i][j]=dis[i][j]=ans[i][j]=0;
	}
	tot=0;
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	read(c),read(t);
	memset(mi,0x3f,sizeof(mi));
	while (t--)
	{
		init();
		read(n);
		for (int i=1;i<n;i++)
		{
			int x,y;
			read(x),read(y);
			add(x,y),add(y,x);
		}
		dfs(1,0);dfs1(1,0,0);
		long long ret=0;
		for (int i=1;i<=n;i++)
		{
			for (int j=1;j<=n;j++) ret=(ret+ans[i][j]*j%mod)%mod;
		}
		cout<<ret<<endl;
	}
	return 0;
} 
