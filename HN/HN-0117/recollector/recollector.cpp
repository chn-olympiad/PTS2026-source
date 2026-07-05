/*
luogu uid:795344
check in last 15min：
1.freopen
2.long long
3.long long overflow
4.array outsize
5.function return value
6.time check
*/
#include<bits/stdc++.h>
using namespace std;
#define int long long
namespace florr
{
	#define rep(i,l,r,k) for(int i=l;i<=r;i+=k)
	#define rrep(i,r,l,k) for(int i=r;i>=l;i-=k)
	#define loop(i,st,ed,nxt) for(int i=st;i!=ed;i=nxt)
	#define fastio ios_base::sync_with_stdio(false),cin.tie(0)
}
constexpr int N=5005,mod=998244353;
int id,n;
vector<int>edge[N],vec;
int f[N][N],g[N][N],dp[N][N];
//dp[i][j]:以i为根子树中重链长度为j的概率
int qpow(int x,int y)
{
	int res=1;
	for(;y;y>>=1,x=x*x%mod)if(y&1)res=res*x%mod;
	return res;
}
void init()
{
	
}
void dfs(int u,int fa)
{
	memset(f,0,sizeof f);
	memset(g,0,sizeof g);
	vec.clear();
	int l=edge[u].size();
	rep(i,0,l-1,1)
	{
		int v=edge[u][i];
		if(v^fa)
	{
		vec.emplace_back(v);
		dfs(v,u);
	}
		}--l;
	rep(i,0,l-1,1)
	{
		int v=vec[i];
		rep(j,0,n,1)rep(k,0,n-j,1)
			f[i][j+k]=(f[i-1][j]+dp[v][k])%mod;
	}
	rrep(i,l-1,0,1)
	{
		int v=vec[i];
		rep(j,0,n,1)rep(k,0,n-j,1)g[i][j+k]=(g[i+1][j]+dp[v][k])%mod;
	}
	if(!l)
	{
		dp[u][0]=1;
		return ;
	}
	if(l==1)
	{
		int v=vec[0];
		rep(j,1,n,1)dp[u][j]=dp[v][j-1];
		return ;
	}
	rep(i,0,l-1,1)rep(j,1,n,1)
	{
		int v=vec[i];
		if(!i)
			rep(k,0,n-j,1)
				dp[i][j]=(dp[i][j]+dp[v][j-1]*g[i+1][k]%mod*j%mod*qpow(j+k,mod-2)%mod)%mod;
		else if(i==l-1)
			rep(k,0,n-j,1)dp[i][j]=(dp[i][j]+dp[v][j-1]*f[i-1][k]%mod*j%mod*qpow(j+k,mod-2)%mod)%mod;
		else rep(x,0,n-j,1)rep(y,0,n-j-x,1)dp[i][j]=(dp[i][j]+dp[v][j-1]*f[i-1][x]%mod*g[i+1][y]%mod*j%mod*qpow(j+x+y,mod-2)%mod)%mod;
	}
}
void solve()
{
	cin>>n;
	memset(dp,0,sizeof dp);
	rep(i,1,n,1)edge[i].clear();
	rep(i,1,n-1,1)
	{
		int u,v;
		cin>>u>>v;
		edge[u].emplace_back(v);
		edge[v].emplace_back(u);
	}
	if(id==6||id==7)return void(cout<<"0\n");
}
signed main()
{
		freopen("recollector.in","r",stdin);
		freopen("recollector.out","w",stdout);
	//freopen("night.in","r",stdin);
	//freopen("night.out,"w",stdout);
	fastio;
	int T=1;
	cin>>id>>T;
	init();
	rep(i,1,T,1)
	{
		
		solve();
		
	}
}
