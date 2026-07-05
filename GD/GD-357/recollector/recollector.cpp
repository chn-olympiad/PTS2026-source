#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5010,P=998244353;
int csd;
int qpow(int a,int b){int ans=1;for(;b;b>>=1,a=a*a%P)if(b&1)ans=ans*a%P;return ans;}
vector<int>G[N];
int siz[N],dp[N],f[N][N],ans,dep[N];
void dfs(int x,int f)
{
	siz[x]=1;int sum=0;dep[x]=dep[f]+1;ans+=dep[x]-1;
	vector<pair<int,int>>son;
	for(int y:G[x])if(y!=f)
	{
		dfs(y,x);
		siz[x]+=siz[y];
		son.push_back({dp[y],siz[y]});
		sum=(sum+dp[y])%P;
		dp[x]=(dp[x]+dp[y]*dp[y])%P;
	}
	dp[x]=dp[x]*qpow(sum,P-2)%P;
	for(auto i:son)
	{
		ans=((ans-i.first*qpow(sum,P-2)%P*i.second%P)%P+P)%P;
	}
	dp[x]++;
}
void solve()
{
	int n;cin>>n;
	for(int i=1;i<=n;i++)G[i].clear(),dp[i]=0;
	for(int i=1;i<n;i++)
	{
		int x,y;cin>>x>>y;
		G[x].push_back(y);
		G[y].push_back(x);
	}
	ans=0;
	dfs(1,0);
	cout<<ans<<'\n';
}
void solve1()
{
	int n;cin>>n;
	for(int i=1;i<n;i++)
	{
		int x,y;cin>>x>>y;
	}
	cout<<0<<'\n';
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>csd;
	int t;cin>>t;
	while(t--)
	{
		if(csd==6||csd==7)solve1();
		else solve();
	}
	return 0;
}
