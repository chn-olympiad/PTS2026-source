//tieyizhong tangyveyang 28103124 SN-0061
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
#define pi pair <int , int>
#define pl pair <ll , ll>
const ll mod = 998244353;
int c , t , n , son[5005] , f[5005] , lc[5005] , siz[5005];
ll gl , tj , ans;
vector <int> E[5005];
il ll qpow (int a , int b)
{
	if (! b) return 1;
	ll x = qpow (a , b >> 1);
	if (b & 1) return x * x % mod * a % mod;
	return x * x % mod;
}
il void dfs (int now , int fa)
{
	f[now] = fa;
	siz[now] = 1;
	for (int i : E[now])
		if (i != fa) dfs (i , now) , siz[now] += siz[i];
}
il void dfs3 (int now)
{
	lc[now] = 1;
	int x = 0;
	for (int i : E[now])
		if (i != f[now])
		{
			dfs3 (i);
			x += lc[i];
			if (i != son[now]) tj += siz[i];
		}
	if (son[now]) (gl *= qpow (x , mod - 2) * lc[son[now]] % mod) %= mod;
	lc[now] += lc[son[now]];
}
il void dfs2 (int now)
{
	if (now > n)
	{
		gl = 1;
		tj = 0;
		dfs3 (1);
		(ans += tj * gl % mod) %= mod;
		return ;
	}
	bool k = 0;
	for (int i : E[now])
		if (i != f[now])
		{
			son[now] = i;
			dfs2 (now + 1);
			k = 1;
		}
	if (! k) son[now] = 0 , dfs2 (now + 1);
}
signed main ()
{
	freopen ("recollector.in" , "r" , stdin);
	freopen ("recollector.out" , "w" , stdout);
	ios :: sync_with_stdio (false);
	cin.tie (0);
	cout.tie (0);
	cin >> c >> t;
	while (t --)
	{
		ans = 0;
		cin >> n;
		for (int i = 1;i < n;i ++)
		{
			int a , b;
			cin >> a >> b;
			E[a].push_back (b);
			E[b].push_back (a);
		}
		dfs (1 , 1);
		dfs2 (1);
		cout << ans << "\n";
		for (int i = 1;i <= 5000;i ++) E[i].clear ();
	}
	return 0;
}
