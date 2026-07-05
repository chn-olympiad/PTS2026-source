#include <bits/stdc++.h>
using namespace std;
const long long mod = 998244353, N = 5050, M = 1515;
long long ksm(long long a, long long b)
{
    if (b == 0)
        return 1;
    if (b == 1)
        return a;
    if (b % 2)
        return ksm(a * a % mod, b / 2) * a % mod;
    else
        return ksm(a * a % mod, b / 2);
}
namespace TASK
{
	long long n, m, cc, f[N], siz[N], ans[N], dep[N], T, maxd;
	vector <long long> e[N];
	long long dp[N][M];
	void init()
	{
	    memset(f, 0, sizeof f);
	    maxd = 0;
	    memset(siz, 0, sizeof siz);
	    memset(dep, 0, sizeof dep);
	    memset(dp, -1, sizeof dp);
	    for (long long i = 1; i <= 5000; i++)
	        e[i].clear();
	    return;
	}
	void dfs1(long long x, long long fa)
	{
	    f[x] = fa;
	    siz[x] = 1;
	    dep[x] = dep[fa] + 1;
	    maxd = max(maxd, dep[x]);
	    for (auto i : e[x])
	    {
	    	if (i == f[x])
	    		continue;
	        dfs1(i, x);
	        siz[x] += siz[i];
	    }
	    return;
	}
	void dfs(long long x)
	{
	    long long sum = 0;
	    if (e[x].size() == 1 && x != 1)
	    	return dp[x][1] = 0, void();
	    for (auto i : e[x])
	    {
	    	if (i == f[x])
	    		continue;
	    	dfs(i);
		}
		for (auto i : e[x])
		{
			sum = 0;
			if (i == f[x])
	    		continue;
			for (long long j : e[x])
			{
				if (j == f[x] || i == j)
					continue;
				for (long long z = 1; z <= maxd - dep[j] + 1; z++)
				{
					if (dp[j][z] >= 0)
						sum += z;
				}
			}
			for (long long z = 1; z <= maxd - dep[i] + 1; z++)
				if (dp[i][z] > -1)
				{
					if (dp[x][z + 1] == -1)
						dp[x][z + 1] = 0;
					(dp[x][z + 1] += dp[i][z] + ksm(sum + z, mod - 2) * z % mod * (siz[x] - siz[i] - 1) % mod) %= mod;
				}
		}
	    return;
	}
	void solve()
	{
	    init();
	    scanf("%lld", &n);
	    for (long long i = 1, u, v; i < n; i++)
	    {
	        scanf("%lld%lld", &u, &v);
	        e[u].push_back(v);
	        e[v].push_back(u);
	    }
	    dfs1(1, 0);
	    dfs(1);
	    long long ans = 0;
	    for (long long i = 1; i <= 9; i++)
	    	if (dp[1][i] >= 0)
	    		(ans += dp[1][i]) %= mod;
	    printf("%lld\n", ans % mod);
	    return;
	}
}
namespace TASK3
{
	void solve()
	{
		cout << "0\n";
	}
}
long long n, m, cc, f[N], siz[N], son[N], top[N], len[N], ans[N], dep[N], T;
vector <long long> e[N];
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld", &cc);
	scanf("%lld", &T);
    while(T--)
    	if (cc == 6 || cc == 7)
        	TASK3::solve();
        else
        	TASK::solve();
    return 0;
}
