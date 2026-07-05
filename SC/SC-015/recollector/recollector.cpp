#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;
#define int long long
#define pii array<int,2>
int n,ans,inv[N],sz[N],dp[N][N],presz[N],sufsz[N],mxl[N];
pii pre[N][N],suf[N][N];
vector<int> e[N];
int read()
{
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void dfs(int u,int fa)
{
	mxl[u]=1;
	for(auto v:e[u]) if(v!=fa) dfs(v,u),ans=(ans-sz[v]+mod)%mod,mxl[u]=max(mxl[u],mxl[v]+1);
	sz[u]=1;
	presz[0]=0;
	pre[0][0]={1,0};
	for(int i=1;i<=e[u].size();i++) 
	{
		int v=e[u][i-1];
		if(v==fa)
		{
			for(int j=0;j<=sz[u];j++) pre[i][j]=pre[i-1][j];
			presz[i]=presz[i-1];
			continue;
		}
		for(int j=0;j<=sz[u];j++)
		{
			if(!pre[i-1][j][0]) continue;
			for(int k=1;k<=sz[v];k++) 
			{
				pre[i][j+k][0]=(pre[i][j+k][0]+pre[i-1][j][0]*dp[v][k])%mod;
				pre[i][j+k][1]=(pre[i][j+k][1]+pre[i-1][j][0]*dp[v][k]%mod*sz[v]%mod*k+pre[i-1][j][1]*dp[v][k])%mod;
			}
		}
		sz[u]+=sz[v];
		presz[i]=presz[i-1]+mxl[v]+1;
	}
	for(int j=1;j<=sz[u];j++) ans=(ans+pre[e[u].size()][j][1]*inv[j])%mod;
	suf[e[u].size()+1][0]={1,0};
	sz[u]=1;
	sufsz[e[u].size()+1]=0;
	for(int i=e[u].size();i>=1;i--)
	{
		int v=e[u][i-1];
		if(v==fa)
		{
			for(int j=0;j<=sz[u];j++) suf[i][j]=suf[i+1][j];
			sufsz[i]=sufsz[i+1];
			continue;
		}
		for(int j=0;j<=sz[u];j++)
		{
			if(!suf[i+1][j][0]) continue;
			for(int k=1;k<=sz[v];k++) 
			{
				suf[i][j+k][0]=(suf[i][j+k][0]+suf[i+1][j][0]*dp[v][k])%mod;
				suf[i][j+k][1]=(suf[i][j+k][1]+suf[i+1][j][0]*dp[v][k]%mod*sz[v]%mod*k+suf[i+1][j][1]*dp[v][k])%mod;
			}
		}
		sz[u]+=sz[v];
		sufsz[i]=sufsz[i+1]+mxl[v]+1;
	}
	
	if(e[u].size()==1) dp[u][1]=1;
	for(int i=1;i<=e[u].size();i++)
	{
		int v=e[u][i-1];
		if(v==fa) continue;
		for(int j=1;j<=sz[v];j++)
		{
			if(!dp[v][j]) continue;
			for(int A=0;A<=presz[i-1];A++)
			{
				if(!pre[i-1][A][0]) continue;
				for(int B=0;B<=sufsz[i+1];B++) 
				{
					dp[u][j+1]=(dp[u][j+1]+j*inv[A+B+j]%mod*pre[i-1][A][0]%mod*suf[i+1][B][0]%mod*dp[v][j])%mod;
				}
			}
		}
	}
	for(int i=0;i<=e[u].size()+1;i++)
	{
		for(int j=0;j<=presz[i];j++) pre[i][j]={0,0};
		for(int k=0;k<=sufsz[i];k++) suf[i][k]={0,0};
	}
}
int qpow(int a,int b)
{
	int ans=1;
	while(b>0)
	{
		if(b&1) ans=ans*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}
void solve()
{
	n=read();
	for(int i=1;i<n;i++)
	{
		int u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	printf("%lld\n",(mod-ans)%mod);
}
void clear()
{
	for(int i=1;i<=n;i++) e[i].clear();
	for(int u=1;u<=n;u++)
	{
		for(int i=1;i<=sz[u];i++) dp[u][i]=0;
	}
	ans=0;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout); 
//	system("fc recollector.out recollector7.ans");
	inv[0]=1;
	for(int i=1;i<=5000;i++) inv[i]=qpow(i,mod-2);
	int ID=read(),T=read();
	while(T--) solve(),clear();
	return 0;
}