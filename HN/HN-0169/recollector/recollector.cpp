#include<bits/stdc++.h>
#define int long long
using namespace std;
constexpr int N=5e3+5,mod=998244353;
vector<int>G[N];
int siz[N],f[N][N],F[N],len[N],sum[N][N],s[N][N],val[N],Sum[N][N],p[N][N],key[N],ans,num[N];
int qpow(int a,int b=mod-2)
{
	int ans=1;
	while(b)
	{
		if(b&1) ans=ans*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}
void dfs(int x,int fa)
{
	siz[x]=len[x]=1;
	key[x]=0;
	int cnt=0,S=0;
	for(int v:G[x])
		if(v!=fa)
		{
			dfs(v,x);
			siz[x]+=siz[v];
			len[x]=max(len[x],len[v]+1);
			s[x][++cnt]=v;
		}
	if(cnt==0)
	{
		F[x]=f[x][1]=val[x]=1;val[x]=qpow(val[x]);
		// cout<<x<<' ';
		// for(int i=1;i<=len[x];i++) cout<<f[x][i]<<' ';cout<<'\n';
		return ;
	}
	if(cnt==1)
	{
		int v=s[x][cnt];
		for(int i=1;i<=len[x];i++) f[x][i]=f[v][i-1];
		F[x]=F[v],val[x]=qpow(val[v]);
		// cout<<x<<' ';
		// for(int i=1;i<=len[x];i++) cout<<f[x][i]<<' ';cout<<'\n';
		return ;
	}
	sum[x][0]=Sum[x][cnt+1]=0;
	int ss=1;
	for(int i=1;i<=cnt;i++) ss=(ss*val[s[x][i]])%mod;
	for(int i=1;i<=cnt;i++)
	{
		int v=s[x][i];
		num[v]=0;
		for(int j=1;j<=len[v];j++)
			num[v]=(num[v]+qpow(f[v][j])*j%mod)%mod;
		num[v]=num[v]*ss%mod*qpow(val[v])%mod;
	}
	for(int i=1;i<=cnt;i++) sum[x][i]=(sum[x][i-1]+num[s[x][i]])%mod;
	for(int i=cnt;i>=1;i--) Sum[x][i]=(Sum[x][i+1]+num[s[x][i]])%mod;
	for(int i=1;i<=cnt;i++)
	{
		int v=s[x][i];
		key[v]=0;
		for(int j=1;j<=len[x];j++)
		{
			p[v][j]
		   =f[v][j-1]*qpow(F[v])%mod*(j-1)%mod*qpow(sum[x][i-1]+Sum[x][i+1])%mod*(val[v])%mod;
			key[v]=(p[v][j]+key[v])%mod;
			f[x][j]=(f[x][j]+p[v][j])%mod;
		}
		key[v]=key[v]%mod;
		S=(S+key[v])%mod;
	}
	int fs=qpow(S);
	for(int i=1;i<=cnt;i++)
	{
		int v=s[x][i];
		// cout<<"key "<<v<<' '<<key[v]<<'\n'; 	
		// cout<<"val "<<v<<' '<<val[v]<<'\n';
		// cout<<"num "<<v<<' '<<num[v]<<'\n';
		ans=(ans+siz[v]*(S-key[v]+mod)%mod*fs%mod)%mod;
	}
	// cout<<x<<' ';
	// for(int i=1;i<=len[x];i++) cout<<f[x][i]<<' ';cout<<'\n';
	F[x]=val[x]=0;
	for(int i=1;i<=len[x];i++)
		F[x]=(F[x]+f[x][i])%mod;
	for(int i=1;i<=len[x];i++)
		val[x]=(val[x]+qpow(f[x][i]))%mod;
}
int zl[N];
void DFS(int x,int fa)
{
	// cout<<x<<'\n';
	siz[x]=1;
	zl[x]=1;
	int S=0,cnt=0;
	for(int v:G[x])
		if(v!=fa)
		{
			DFS(v,x);
			siz[x]+=siz[v];
			s[x][++cnt]=v;
			S=(S+zl[v])%mod;
		}
	if(cnt==0) return void();
	int fS=qpow(S);
	for(int i=1;i<=cnt;i++)
		zl[x]=(zl[x]+zl[s[x][i]]*zl[s[x][i]]%mod*fS%mod)%mod,
		ans=(ans+siz[s[x][i]]*(S-zl[s[x][i]]+mod)%mod*fS%mod)%mod;
}
void Main()
{
	int n,u,v,flag=1;
	cin>>n;ans=0;
	for(int i=1;i<=n;i++)
		for(int j=0;j<=n;j++)
			f[i][j]=0;
	for(int i=1;i<=n;i++) G[i].clear();
	for(int i=1;i<n;i++)
	{
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
		if(u==i&&v==i+1) flag&=1;
		else flag=0;
	}
	// if(flag) return cout<<"0\n",void();
	dfs(1,0);
	// DFS(1,0);
	cout<<ans<<'\n';
	// cout<<'\n';
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	// cout<<(qpow(3)*10%mod+1)%mod<<'\n';
	while(t--) Main();
	return 0;
}