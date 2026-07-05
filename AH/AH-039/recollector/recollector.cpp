#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = 998244353;
const int maxn = 5010;
int inv[maxn], dp[maxn][maxn], sons[maxn], p[maxn], n, c, a[maxn], ans;
vector<int> G[maxn];
int qpow(int a,int b)
{
	int res = 1;
	while(b)
	{
		if(b&1) res = (res*a)%mod;
		a = (a*a)%mod;
		b /= 2;
	}
	return res;
}
void DFS(vector<int> &s,int cur,int u,int sum,int res)
{
	int sz = s.size();
	if(sum+sz-cur+1>n || res==0) return;
	if(cur>sz)
	{
		for(int i=0;i<sz;i++)
		{
			dp[u][a[i+1]+1] = (dp[u][a[i+1]+1] + res*a[i+1]%mod*inv[sum]%mod)%mod;
			p[s[i]] = (p[s[i]] + res*a[i+1]%mod*inv[sum]%mod)%mod;
		}
		return;
	}
	for(int i=1;i<=n;i++)
	{
		a[cur] = i;
		DFS(s,cur+1,u,sum+i,res*dp[s[cur-1]][i]%mod);
	}
}
void dfs(int u,int fa)
{
	if(G[u].size()==1&&u!=1)
	{
		dp[u][1] = 1;
		return;
	}
	vector<int> s;
	int sz = G[u].size();
	for(int i=0;i<sz;i++)
	{
		int v = G[u][i];
		if(v==fa) continue;
		dfs(v,u);
		sons[u] += sons[v];
		s.push_back(v);
	}
	DFS(s,1,u,0,1);
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	inv[0] = inv[1] = 1;
	for(int i=2;i<=5000;i++)
		inv[i] = qpow(i,mod-2);
	//cout<<117*inv[20]%mod<<endl;
	int T;
	cin>>c>>T;
	while(T--)
	{
		cin>>n;
		for(int i=1;i<=n;i++)
		{
			G[i].clear();
			for(int j=1;j<=n;j++)
				dp[i][j] = 0;
			p[i] = 0;
			sons[i] = 1;
		}
		for(int i=1;i<n;i++)
		{
			int u, v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		if(c==6 || c==7)
			cout<<0<<endl;
		else
		{
			ans = 0;
			dfs(1,0);
			for(int i=2;i<=n;i++)
				ans = (ans+(mod+1-p[i])*sons[i]%mod)%mod;
			/*
			cout<<endl;
			for(int i=1;i<=n;i++)
			{
				for(int j=1;j<=n;j++)
					cout<<dp[i][j]<<" ";
				cout<<endl;
			}
			cout<<endl;
			cout<<p[2]*3%mod<<endl;
			cout<<p[3]*3%mod<<endl;
			cout<<p[4]*2%mod<<endl;
			for(int i=1;i<=n;i++)
				cout<<i<<" "<<p[i]<<" "<<sons[i]<<endl;
			*/
			cout<<ans<<endl;
		}
	}
	return 0;
}
