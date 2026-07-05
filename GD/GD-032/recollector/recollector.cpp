#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using PII=pair<int,int>;
using VI=vector<int>;
#define PB emplace_back
#define PPB pop_back
#define ALL(x) x.begin(),x.end()
#define MP make_pair
#define fi first
#define se second
#define endl '\n'

const int N=5005,MOD=998244353;
int n,inv[N];
int dp[N][N],tdp[N][N],sz[N],hi[N];
VI g[N];
int ans,smp[N];

int pw(int x,int y=MOD-2)
{
	int r=1;
	for(;y;y>>=1,x=1ll*x*x%MOD)if(y&1)r=1ll*r*x%MOD;
	return r;
}

void dfs(int x,int fa)
{
	sz[x]=hi[x]=1;
	if(g[x].size()-(x!=1)==0)
	{
		dp[x][1]=1;
		return;
	}
	int sh=0;
	tdp[x][0]=1;
	for(int y:g[x])
		if(y!=fa)
		{
			dfs(y,x);
			sz[x]+=sz[y],hi[x]=max(hi[x],hi[y]+1);
			for(int i=sh;~i;i--)
			{
				for(int j=1;j<=hi[y];j++)
					tdp[x][i+j]=(tdp[x][i+j]+1ll*tdp[x][i]*dp[y][j])%MOD;
				tdp[x][i]=0;
			}
			sh+=hi[y];
		}
	for(int y:g[x])
		if(y!=fa)
		{
			int _inv=pw(dp[y][hi[y]]);
			for(int i=sh-hi[y];~i;i--)
			{
				smp[i]=tdp[x][i+hi[y]];
				for(int j=i+1;j<=min(sh-hi[y],i+hi[y]);j++)
					smp[i]=(smp[i]+1ll*(MOD-smp[j])*dp[y][i+hi[y]-j])%MOD;
				smp[i]=1ll*smp[i]*_inv%MOD;
				//cerr<<"smp "<<smp[i]<<endl;
			}
			int hvy=0;
			for(int i=1;i<=hi[y];i++)
			{
				int cur=0;
				for(int j=0;j<=sh-hi[y];j++)
					cur=(cur+1ll*dp[y][i]*smp[j]%MOD*i%MOD*inv[i+j])%MOD;
				//cerr<<"cur = "<<cur<<endl;
				(dp[x][i+1]+=cur)%=MOD;
				(hvy+=cur)%=MOD;
			}
			ans=(ans+(1ll+MOD-hvy)*sz[y])%MOD;
		}
	for(int i=0;i<=sh;i++)tdp[x][i]=0;
	//cerr<<x<<": [";
	//for(int i=1;i<=hi[x];i++)cerr<<dp[x][i]<<",]"[i==hi[x]];
	//cerr<<endl;
}

int main()
{
#ifndef LOCAL
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
#endif
	ios::sync_with_stdio(0),cin.tie(0);

	for(int i=1;i<N;i++)
		inv[i]=i==1?1:1ll*(MOD-MOD/i)*inv[MOD%i]%MOD;
	
	int SUB,_; cin>>SUB>>_; while(_--)
{
	cin>>n;
	for(int i=1,u,v;i<n;i++)cin>>u>>v,g[u].PB(v),g[v].PB(u);

	ans=0;
	dfs(1,0);

	cout<<ans<<endl;

	for(int i=1;i<=n;i++)
	{
		g[i].clear();
		for(int j=1;j<=hi[i];j++)dp[i][j]=0;
	}
}

	return 0;
}