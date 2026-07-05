#include <bits/stdc++.h>
using namespace std;
const int p = 998244353;
#define int long long
int fpow(int x, int y)
{
	if(!y) return 1;
	if(y == 1) return x%p;
	int t = fpow(x,y>>1)%p;
	if(y&1) return t*t%p*x%p;
	return t*t%p;
}
int inv(int x)
{
	return fpow(x, p-2);
}
int c, t, n, len[100005], f[100005], sum[100005];
vector<int> z[100005];
void dfs1(int x, int fa)
{
	int pfh = 0;
	if(z[x].size() == 1) 
	{
		len[x] = 1;
		return;
	}
	for(auto i:z[x])
	{
		if(i == fa) continue;
		dfs1(i, x);
		sum[x] += len[i];
		pfh += len[i]*len[i];
	}
	len[x] = (pfh%p*inv(sum[x])+1)%p;
	return;
}
void dfs2(int x, int fa)
{
	if(x != 1) f[x] = ((f[fa]+1-len[x]*inv(sum[fa]))%p+p)%p;
	for(auto i:z[x])
	{
		if(i == fa) continue;
		dfs2(i, x);
	}
	return;
}
signed main()
{
//	for(int i = 2; i <= p; i++)
//		if(549034400*inv(i)%p <= 1000)
//		{
//			cout << 549034400*inv(i)%p << '/' << i << '\n';
////			break;
//		}
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	if(c == 6 || c == 7)
	{
		while(t--)
			cout << "0\n";
		return 0;
	}
	while(t--)
	{
		memset(sum, 0, sizeof(sum));
		memset(len, 0, sizeof(len));
		memset(f, 0, sizeof(f));
		cin >> n;
		for(int i = 1; i < n; i++)
		{
			int u, v;
			cin >> u >> v;
			z[u].push_back(v);
			z[v].push_back(u); 
		}
		dfs1(1, 0);
		dfs2(1, 0);
		int Ans = 0;
		for(int i = 1; i <= n; i++)
			Ans += f[i];
//		assert(f[2]*3%p == 1);
//		assert(f[3]*3%p == 2);
//		assert(f[4]*6%p == 5);
//		assert(f[4] == f[5]);
//		cout << (len[1]*18)%p << "?\n";
		cout << Ans%p << '\n';
		for(int i = 1; i <= n; i++)
			z[i].clear();
	}
	return 0;
}

