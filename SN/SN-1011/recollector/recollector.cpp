#include<bits/stdc++.h>
#define ll long long 
#define maxn 5005 
#define mod 998244353 
using namespace std;
ll c,T,n,dp[maxn][maxn],sum[maxn][maxn],siz[maxn],ans,tp[maxn],tmp[maxn];
vector<ll> edge[maxn];
void add(ll &x,ll y) {x+=y; if(x>=mod) x-=mod;}
ll cal(ll x,ll T)
{
	ll ret=1,tt=x;
	while(T)
	{
		if(T&1) ret=ret*tt%mod;
		T>>=1; tt=tt*tt%mod;
	}
	return ret;
}
void dfs(ll now,ll fa)
{
	siz[now]=1; //dp[i][j]表示考虑完i的子树,链长为j的概率,tp[i]表示考虑长度和为i的概率
	ll flag=0; for(auto to:edge[now]) if(to^fa) dfs(to,now),flag=1;
	memset(tp,0,sizeof(tp)); if(!flag) {dp[now][1]=1; return;}
	for(auto x:edge[now]) if(x^fa)
	{
		memset(tp,0,sizeof(tp)); tp[0]=1; siz[now]=1;
		for(auto to:edge[now]) if(to^fa)
		{
			if(to==x) continue;
			for(int i=0;i<=siz[now];i++) tmp[i]=tp[i],tp[i]=0;
			for(int i=0;i<=siz[now];i++) for(int j=1;j<=siz[to];j++)
			{
				add(tp[i+j],tmp[i]*dp[to][j]%mod);
			}
			siz[now]+=siz[to];
		}
		ll tt=0;
		for(ll i=1;i<=siz[x];i++)
		{
			for(int j=0;j<=siz[now];j++)
			{
				if(!tp[j]||!dp[x][i]) continue;
				ll p=dp[x][i]*tp[j]%mod*cal(i+j,mod-2)%mod*i%mod;
				add(dp[now][i+1],p); add(tt,p);
			}
		}
		tt=mod+1-tt; add(ans,tt*siz[x]%mod);
	}
	siz[now]=1; for(auto to:edge[now]) if(to^fa) siz[now]+=siz[to];
}
int main()
{
	ios::sync_with_stdio(false); cin.tie(0);
	freopen("recollector.in","r",stdin); freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n; ll flag=0; for(int i=1;i<=n;i++) edge[i].clear();
		for(int i=1;i<n;i++)
		{
			ll u,v; cin>>u>>v; edge[u].push_back(v); edge[v].push_back(u);
			if(u^i||v^i) flag=1;
		}
		if(!flag) {cout<<"0\n"; continue;}
		ans=0; memset(dp,0,sizeof(dp)); dfs(1,1); cout<<ans<<"\n";
	}
	return 0;
}
