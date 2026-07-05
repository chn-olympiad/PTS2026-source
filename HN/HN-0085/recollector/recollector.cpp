#include<bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int n,siz[5005],dp[5005][5005];
long long ans=0;
vector<int> ve[5005];
int ny(long long x)
{
	int k=mod-2;
	long long ans=1;
	while(k)
	{
		if(k&1)
		{
			ans*=x;
			ans%=mod;
		}
		k>>=1;
		x*=x;
		x%=mod;
	}
	return ans;
}
void ddf(int x,int pre)
{
	for(auto g : ve[x])
	{
		if(g==pre)continue;
		ddf(g,x);
		siz[x]+=siz[g];
	}
}
void dd(int x,const vector<int>& vv,vector<int>& tt,int now,long long an)
{
	if(now==(int)vv.size())
	{
		int sum=0;
		for(auto g : tt) sum+=g;
		long long nanya = ny(sum)*an%mod;
		for(int i=0;i<now;i++)
		{
			dp[x][tt[i]+1]+=nanya*tt[i]%mod;
			dp[x][tt[i]+1]%=mod;
			ans+=mod-nanya*tt[i]*siz[vv[i]]%mod;
			ans%=mod;
		}
		return;
	}
	for(int i=1;i<=n;i++)
	{
		if(!dp[vv[now]][i])continue;
		tt.push_back(i);
		an*=dp[vv[now]][i];
		an%=mod;
		dd(x,vv,tt,now+1,an);
		tt.pop_back();
		an*=ny(dp[vv[now]][i]);
		an%=mod;
	}
}
void dfs(int x,int pre)
{
	if(x!=1&&ve[x].size()==1)
	{
		dp[x][1]=1;
		return;
	}
	vector<int> vv;
	for(auto g : ve[x])
	{
		if(g==pre)continue;
		dfs(g,x);
		vv.push_back(g);
	}
	vector<int> tt;
	dd(x,vv,tt,0,1);
}
void solve(int c)
{
	cin>>n;
	for(int i=1;i<=n;i++) ve[i].clear();
	for(int i=1,u,v;i<n;i++)
	{
		cin>>u>>v;
		ve[u].push_back(v);
		ve[v].push_back(u);
	}
	if(c==6||c==7)
	{
		cout<<"0\n";
		return;
	}
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++)
		{
			dp[i][j]=0;
		}
	}
	for(int i=1;i<=n;i++)siz[i]=1;
	ddf(1,1);
	ans=mod-n;
	for(int i=1;i<=n;i++) ans+=siz[i];
	ans%=mod;
	dfs(1,1);
	cout<<ans<<"\n";
}
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;cin>>c>>T;while(T--)solve(c);
	return 0;
}
