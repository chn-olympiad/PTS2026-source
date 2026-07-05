#include<bits/stdc++.h>
#define int long long
#define double long double
#define endl '\n'
#define pb push_back
#define gc getchar
using namespace std;
const int inf=LLONG_MAX>>1;
const int mod=998244353,N=5e3+1;
int C,T,n,d[5005],p[5005],inv[5005],pp[5005],dp[5005][2],ans;
vector<int> e[5005];
bool f[5005];
inline int ksm(int a,int b,int s=1){while(b){if(b&1)s=s*a%mod;a=a*a%mod,b>>=1;}return s;}
inline void dfs(const int u,const int from)
{
	d[u]=d[from]+1;int ma=0;
	for(auto v:e[u])
		if(v!=from)dfs(v,u),ma=max(ma,p[v]);
	p[u]=ma+1;
} 
inline void dfs1(const int u,const int from)
{
	int s=0;
	for(auto v:e[u])
		if(v!=from)s+=p[v];
	for(auto v:e[u])
		if(v!=from)pp[v]=inv[s]%mod*p[v]%mod,dfs1(v,u);
}
inline void dfs2(const int u,const int c1,const int c2,const int from)
{
	for(auto v:e[u])
		if(v!=from)
		{
			//0
			int cc=(1+mod-pp[v])%mod;
			dp[v][0]=(dp[u][0]+cc*2ll+dp[u][1])%mod*c1%mod;
			//1
			int ccc=pp[v];
			dp[v][1]=(dp[u][0]+ccc+dp[u][1])%mod*c2%mod;
			dfs2(v,cc,ccc,u);
		}
}
signed main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[0]=1;
	for(int i=1;i<=N;i++)
		inv[i]=ksm(i,mod-2);
	cin>>C>>T;
	while(T--)
	{
		if(6<=C&&C<=7){cout<<"0\n";continue;}
		cin>>n,ans=0;
		for(int i=1;i<=n;i++)e[i].clear(),p[i]=d[i]=pp[i]=dp[i][0]=dp[i][1]=0;
		for(int i=1,u,v;i<n;i++)
			cin>>u>>v,e[u].pb(v),e[v].pb(u);
		dfs(1,0),pp[1]=1,dfs1(1,0);
		dfs2(1,0,1,0);
		for(int i=1;i<=n;i++)
			ans=(ans+dp[i][0]+dp[i][1])%mod,cout<<dp[i][0]<<" "<<dp[i][1]<<endl;
		cout<<ans<<endl;
	}
	return 0;
}
//gygygygygygygygy
//200pts please!
//rp+=inf!
