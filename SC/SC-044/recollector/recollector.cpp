#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;
int n;
int qpow(int a,int p)
{
	int res=1;
	while(p)
	{
		if(p&1) res=1ll*res*a%mod;
		a=1ll*a*a%mod,p>>=1;
	}
	return res;
}
int dp[N][N],sz[N],Ans;
map<int,int> s,t;
vector<int> G[N];
void dfs(int u,int f)
{
	sz[u]=1;
	for(auto v:G[u])
	{
		if(v==f) continue;
		dfs(v,u);
		sz[u]+=sz[v];
	}
	for(auto v:G[u])
	{
		if(v==f) continue;
		s.clear();
		s[0]=1;
		for(auto v2:G[u])
		{
			if(v2==f||v==v2) continue;
			t=s,s.clear();
			for(int i=1;i<=n;i++)
			{
				if(!dp[v2][i]) continue;
				for(auto x:t)
					if(s.find(x.first+i)==s.end()) s[x.first+i]=1ll*x.second*dp[v2][i]%mod;
					else (s[x.first+i]+=1ll*x.second*dp[v2][i]%mod)%=mod;
			}
		}
		int rs=0;
		for(int i=1;i<=n;i++)
		{
			if(!dp[v][i]) continue;
//			cout<<v<<' '<<i<<' '<<dp[v][i]<<'\n';
			for(auto x:s)
				(dp[u][i+1]+=1ll*dp[v][i]*i%mod*qpow(x.first+i,mod-2)%mod*x.second%mod)%=mod,
				(rs+=1ll*dp[v][i]*i%mod*qpow(x.first+i,mod-2)%mod*x.second%mod)%=mod;
		}
		(Ans+=1ll*(mod+1-rs)*sz[v]%mod)%=mod;
	}
	if(sz[u]==1) dp[u][1]=1;
	else dp[u][1]=0;
}
inline void solve()
{
	memset(dp,0,sizeof dp);
	scanf("%d",&n);
	for(int i=1;i<=n;i++) G[i].clear();
	for(int i=1,u,v;i<n;i++)
	{
		scanf("%d%d",&u,&v);
		G[u].emplace_back(v);
		G[v].emplace_back(u);
	}
	Ans=0;
	dfs(1,0);
	cout<<Ans<<'\n';
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0);
	int t=1;scanf("%d",&t),scanf("%d",&t);
	while(t--) solve();
	return 0;
}