#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353;
int testid,test,n,dp[5005][5005],tmp[5005],dep[5005],sz[5005],ans;
vector<int> v[5005];

int fast_power(int x,int y)
{
	int ret = 1;
	while (y)
	{
		if (y&1) ret = ret*x%mod;
		x = x*x%mod;
		y >>= 1;
	}
	return ret;
}

void dfs(int now,int from)
{
	dep[now] = sz[now] = 1;
	dp[now][0] = 1;
	bool flag = false;
	for (int i = 1;i <= sz[now];i++) dp[now][i] = 0;
	for (int i:v[now])
	{
		if (i == from) continue;
		flag = true;
		dfs(i,now);
		for (int j = 0;j <= sz[now];j++) tmp[j] = 0;
		for (int j = 0;j < sz[now];j++)
		{
			for (int k = dep[i];k >= 1;k--)
			{
				tmp[j+k] = (tmp[j+k]+dp[now][j]*dp[i][k])%mod;
			}
		}
		for (int j = 0;j <= sz[now];j++) dp[now][j] = tmp[j];
		dep[now] = max(dep[now],dep[i]+1);
		sz[now] += sz[i];
	}
	if (now == 2)
	{
		cout << "***";
		for (int j = 1;j <= sz[now];j++) cout << dp[now][j] << ' ';
		cout << endl;
	}
	for (int i = 1;i <= sz[now];i++) tmp[i] = 0;
	for (int i:v[now])
	{
		if (i == from) continue;
		int sum = 0;
		for (int j = 0;j <= sz[now]-sz[i];j++)
		{
			for (int k = 1;k <= dep[i];k++)
			{
				dp[now][j+k] = (dp[now][j+k]-dp[now][j]*dp[i][k]%mod+mod)%mod;
			}
		}
		if (now == 2)
		{
			cout << "***";
			for (int j = 1;j <= sz[now];j++) cout << dp[now][j] << ' ';
			cout << endl;
		}
		int val = 0;
		for (int j = 1;j <= dep[i];j++)
		{
			for (int k = 0;k <= sz[now];k++)
			{
				val += j*dp[i][j]%mod*dp[now][k]%mod*fast_power(j+k,mod-2)%mod;
			}
		}
		val %= mod;
		ans = (ans+1-val+mod)%mod;
		for (int j = 1;j <= dep[i];j++) tmp[j+1] = (tmp[j+1]+val*dp[i][j])%mod;
		for (int k = dep[i];k >= 1;k--)
		{
			for (int j = 1;j <= sz[now]-sz[i];j++)
			{
				dp[now][j+k] = (dp[now][j+k]+dp[now][j]*dp[i][k])%mod;
			}
		}
		if (now == 2)
		{
			cout << "***";
			for (int j = 1;j <= sz[now];j++) cout << dp[now][j] << ' ';
			cout << endl;
		}
	}
	if (!flag) tmp[1] = 1;
	for (int i = 1;i <= dep[now];i++) dp[now][i] = tmp[i];
	cout << now << ':';
	for (int i = 1;i <= dep[now];i++) cout << dp[now][i] << ' ';
	cout << '\n';
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	cout << 35*fast_power(6,mod-2)%mod << endl;
	cin >> testid >> test;
	while (test--)
	{
		cin >> n;
		for (int i = 1;i <= n;i++) v[i].clear();
		int uu,vv;
		for (int i = 1;i < n;i++)
		{
			cin >> uu >> vv;
			v[uu].push_back(vv);
			v[vv].push_back(uu);
		}
		dfs(1,1);
		cout << ans << '\n';
	}
	return 0;
}
