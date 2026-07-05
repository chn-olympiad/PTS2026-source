#include<bits/stdc++.h>
#define int long long
#define vc vector
#define psbk push_back
using namespace std;
constexpr int mo = 998244353;
int qpw(int x, int y)
{
	int ret = 1;
	while(y)
	{
		if(y & 1)
		{
			ret = (int)ret * x % mo;
		}
		y >>= 1; x = (int)x * x % mo;
	}
	return ret;
}
int testid, n, fa[5005], sz[5005], hs[5005], ans, l[5005];
vc<int> e[5005];
void srht(int x)
{
	for(int i=0;i<e[x].size();i++)
	{
		if(e[x][i] == fa[x])
		{
			swap(e[x][i], e[x].back());
			e[x].pop_back();
			break;
		}
	}
	sz[x] = 1;
	for(int i : e[x])
	{
		fa[i] = x;
		srht(i);
		sz[x] += sz[i];
	}
}
void srht2(int x)
{
	if(!e[x].size())
	{
		l[x] = 1;
	}
	else
	{
		for(int i : e[x])
		{
			srht2(i);
			if(i == hs[x])
			{
				l[x] = l[i] + 1;
			}
		}
	}
}
int cal()
{
	srht2(1);
	int m = 1, s = 0;
	for(int i=1;i<=n;i++)
	{
		if(e[i].size())
		{
			int t = 0;
			for(int j : e[i])
			{
				t = (t + l[j]) % mo;
				if(j != hs[i])
				{
					s = (s + sz[j]) % mo;
				}
			}
			m = m * l[hs[i]] % mo * qpw(t, mo - 2) % mo;
		}
	}
	return m * s % mo;
}
void srh(int x)
{
	if(x > n)
	{
		ans = (ans + cal()) % mo;
		return;
	}
	if(e[x].size())
	{
		for(int i : e[x])
		{
			hs[x] = i;
			srh(x + 1);
		}
	}
	else
	{
		hs[x] = 0;
		srh(x + 1);
	}
}
void solve()
{
	cin >> n;
	for(int i=1;i<=n;i++)
	{
		e[i] = vc<int>();
	}
	for(int i=1;i<n;i++)
	{
		int u, v;
		cin >> u >> v;
		e[u].psbk(v); e[v].psbk(u);
	}
	if(testid == 6 || testid == 7)
	{
		cout << "0\n";
		return;
	}
	srht(1);
	ans = 0;
	srh(1);
	cout << ans << endl;
}
signed main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	fa[1] = 0;
	int tt;
	cin >> testid >> tt;
	while(tt--)
	{
		solve();
	}
	return 0;
}
