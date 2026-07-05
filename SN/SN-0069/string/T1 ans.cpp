#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353;
int testid,test,n,dp[50005],sum[50005],ans;
vector<int> v[50005];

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

signed main()
{
	freopen("recollector1.in","r",stdin);
//	freopen("recollector.out","w",stdout);
	cout << 117*fast_power(20,mod-2)%mod << endl;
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
	}
	return 0;
}
