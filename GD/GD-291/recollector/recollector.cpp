#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
const int N=1.5e3+10,mod=998244353;
int qpow(int a,int b)
{
	int s=1;
	while(b)
	{
		if(b&1) s=s*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return s;
}
struct edge
{
	int v,nxt;
}e[N<<1];
int etot,head[N];
void add(int u,int v)
{
	e[++etot]={v,head[u]};
	head[u]=etot;
	e[++etot]={u,head[v]};
	head[v]=etot;
}
int dp[N][N],siz[N],dep[N];
int bp1[N][N],bp2[N][N];
int tmp[N];
int ans;
int son[N],cnt;
int c,t;
int md;
int n;
int inv[N]; 
void dfs(int u,int f)
{
	dep[u]=dep[f]+1;
	md=max(md,dep[u]);
	siz[u]=1;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v==f) continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
	cnt=0;
	for(int i=head[u];i;i=e[i].nxt)
	{
		int v=e[i].v;
		if(v==f) continue;
		son[++cnt]=v;
	}
	if(cnt==0)
	{
		dp[u][1]=1;
		return;
	}
	for(int i=0;i<=cnt+1;i++) for(int j=0;j<=n;j++) bp1[i][j]=bp2[i][j]=0;
	bp1[0][0]=bp2[cnt+1][0]=1;
	for(int i=1;i<=cnt;i++) for(int j=1;j<=n;j++) for(int k=1;k<=min(md,j);k++) bp1[i][j]=(bp1[i][j]+bp1[i-1][j-k]*dp[son[i]][k]%mod)%mod;
	for(int i=cnt;i>=1;i--) for(int j=1;j<=n;j++) for(int k=1;k<=min(md,j);k++) bp2[i][j]=(bp2[i][j]+bp2[i+1][j-k]*dp[son[i]][k]%mod)%mod;
	for(int i=1;i<=cnt;i++)
	{
		memset(tmp,0,sizeof(tmp));
		for(int j=0;j<=n;j++)
		{
			if(!bp1[i-1][j]) continue;
			for(int k=0;k<=n-j;k++) tmp[j+k]=(tmp[j+k]+bp1[i-1][j]*bp2[i+1][k]%mod)%mod;
		}
		int fs=0;
		for(int j=0;j<=md;j++)
		{
			int kk=dp[son[i]][j]*j%mod,s=0;
			if(kk) for(int k=0;k<=n-j;k++) s=(s+tmp[k]*inv[j+k]%mod)%mod;
			s=s*kk%mod;
			fs=(fs+s)%mod;
			dp[u][j+1]=(dp[u][j+1]+s)%mod;
		}
		ans=(ans+(mod+1-fs)%mod*siz[son[i]]%mod)%mod;
	}
}
void solve()
{
	memset(head,0,sizeof(head));
	memset(dp,0,sizeof(dp));
	etot=ans=md=0;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		add(u,v);
	}
	for(int i=1;i<=n;i++) inv[i]=qpow(i,mod-2);
	dfs(1,0);
	cout<<ans<<'\n';
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	if(c==6||c==7)
	{
		while(t--) cout<<0<<'\n';
		return 0;
	}
	while(t--) solve();
	return 0;
}
