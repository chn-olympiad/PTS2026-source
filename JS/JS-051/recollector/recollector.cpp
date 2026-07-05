#include <bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
#define fi first
#define se second
#define mk make_pair
const int siz=5e3+10,mod=998244353;
vector<int> v[siz],e[siz];
int ans[siz],sz[siz],fa[siz],ss[siz],iv[siz],dp[siz][siz],pr[siz][siz],sf[siz][siz],dq[siz],res=0;
int qpow(int a,int b){int ans=1;while(b){if(b&1)ans=1ll*ans*a%mod;a=1ll*a*a%mod,b>>=1;}return ans;}
void dfs(int x,int pr)
{
	fa[x]=pr,sz[x]=1;
	for(int y:e[x])
		if(y!=pr)dfs(y,x),sz[x]+=sz[y];
}
void dfa(int x)
{
	if(v[x].size()==0)
	{
		dp[x][1]=1;
		return;
	}
//	cerr<<x<<'\n';
	int las=-1,sum=0;
	for(int h=0;h<v[x].size();h++)
	{
		int y=v[x][h];
		dfa(y);
		if(las==-1)
		{
			for(int i=0;i<=sz[y];i++)
				pr[y][i]=dp[y][i];
		}
		else
		{
			for(int i=0;i<=sum;i++)
				for(int j=0;j<=sz[y];j++)
					pr[y][i+j]=(pr[y][i+j]+1ll*pr[las][i]*dp[y][j]%mod)%mod;
		}
		sum+=sz[y],ss[y]=sum,las=y;
	}
	las=-1,sum=0;
	for(int i=v[x].size()-1;i>=0;i--)
	{
		int y=v[x][i];
		if(las==-1)
		{
			for(int i=0;i<=sz[y];i++)
				sf[y][i]=dp[y][i];
		}
		else
		{
			for(int i=0;i<=sum ;i++)
				for(int j=0;j<=sz[y];j++)
					sf[y][i+j]=(sf[y][i+j]+1ll*sf[las][i]*dp[y][j]%mod)%mod;
		}
		sum+=sz[y],las=y;
	}
	if(v[x].size()==1)
	{
		ans[v[x][0]]=1;int y=v[x][0];
		for(int i=0;i<=sz[y];i++)
			dp[x][i+1]=dp[y][i];
		return;
	}
	for(int h=0;h<v[x].size();h++)
	{
		int y=v[x][h];
		if(!h)
		{
			int z=v[x][h+1];
			for(int i=1;i<=sz[x]-sz[y];i++)
				for(int j=1;j<=sz[y];j++)
				{
					dp[x][j+1]+=1ll*sf[z][i]*dp[y][j]%mod*iv[i+j]%mod*j%mod;
					ans[y]+=1ll*sf[z][i]*dp[y][j]%mod*iv[i+j]%mod*j%mod;
					dp[x][j+1]%=mod,ans[y]%=mod;
				//	cerr<<i<<' '<<j<<' '<<dp[y][j]<<' '<<sf[z][i]<<' '<<i+j<<' '<<ans[y]<<'\n';
				}
		}
		else if(h==v[x].size()-1)
		{
			int z=v[x][h-1];
			for(int i=1;i<=sz[x]-sz[y];i++)
				for(int j=1;j<=sz[y];j++)
				{
					dp[x][j+1]+=1ll*pr[z][i]*dp[y][j]%mod*iv[i+j]%mod*j%mod;
					ans[y]+=1ll*pr[z][i]*dp[y][j]%mod*iv[i+j]%mod*j%mod;
					dp[x][j+1]%=mod,ans[y]%=mod;
				}
		}
		else
		{
			int z=v[x][h-1],r=v[x][h+1];
			for(int i=1;i<=sz[x]-sz[y];i++)dq[i]=0;
			for(int i=1;i<=ss[z];i++)
				for(int j=1;j<=sz[x]-sz[y]-ss[z];j++)
					dq[i+j]=(dq[i+j]+1ll*pr[z][i]*sf[r][j]%mod)%mod;
			for(int i=1;i<=sz[x]-sz[y];i++)
				for(int j=1;j<=sz[y];j++)
				{
					dp[x][j+1]=(dp[x][j+1]+1ll*dq[i]*dp[y][j]%mod*iv[i+j]%mod*j%mod)%mod;
					ans[y]+=1ll*dq[i]*dp[y][j]%mod*iv[i+j]%mod*j%mod,ans[y]%=mod;
				}
		}
	}
}
void dfb(int x,int w)
{
//	cerr<<x<<' '<<ans[x]<<' '<<w<<'\n';
	res=(res+w)%mod;
	for(int y:v[x])
		dfb(y,(w+1+mod-ans[y])%mod);
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	for(int i=1;i<siz;i++)iv[i]=qpow(i,mod-2);
	while(t--)
	{
		int n;
		cin>>n;
		for(int i=1,x,y;i<n;i++)
			cin>>x>>y,e[x].push_back(y),e[y].push_back(x);
		dfs(1,0);
		for(int i=1;i<=n;i++)
			for(int j:e[i])if(j!=fa[i])
				v[i].push_back(j);
		dfa(1),dfb(1,0);
		cout<<res<<'\n';
		res=0;
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<siz;j++)sf[i][j]=0;
			for(int j=1;j<=sz[i];j++)dp[i][j]=0;
			for(int j=1;j<=ss[i];j++)pr[i][j]=0;
			v[i].clear(),e[i].clear(),ans[i]=sz[i]=ss[i]=fa[i]=dq[i]=0;
		}
	}
	cerr<<clock()<<'\n';
	return 0;
}
/*
CCF i love you
give me 100pts pls!!!!!
luogu 741225
*/