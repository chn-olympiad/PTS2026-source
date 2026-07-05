#include <bits/extc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;

constexpr int MAXN = 2e3 + 5,N = 2e3,inf = 0x3f3f3f3f3f3f3f3f;
int Case,T;
int n,k,s,dp[MAXN];
pii f[MAXN];
inline void write(int n,int S)
{
	for(int i = 1;i <= n;i++)
	{
		cout << (S & 1);
		S >>= 1;
	}
}
inline bool cmp(int m,int S)
{
	for(int i = 0;i < min(n,m);i++)
	{
		if(((s >> i) & 1) != ((S >> i) & 1))
			return ((S >> i) & 1) < ((s >> i) & 1);
	}
	return m < n;
}
inline bool check(int m,int S)
{
	bool flg = 1;
	for(int l = 0,r;l + n - 1 < m;l++)
	{
		r = l + n - 1;
		if(((S >> l) & ((1 << (r - l + 1)) - 1)) == s)
		{
			flg = 0;
			break;
		}
	}
	if(flg)
		return 0;
	int cnt = 0;
	for(int l = 0;l < m;l++)
	{
		for(int r = l;r < m;r++)
		{
			if(cmp(r - l + 1,(S >> l) & ((1 << (r - l + 1)) - 1)))
				++cnt;
			if(cnt > k)
				return 0;
		}
	}
	return (cnt == k);
}
inline int getVal(int m)
{
	if(m < n)
		return m * (m + 1) / 2;
	else
		return (n - 1) * (2 * m - n + 2) / 2;
}
inline void Solve()
{
	if(Case <= 3)
	{
		cin >> n >> k;
		char ch;
		s = 0;
		for(int i = 0;i < n;i++)
		{
			cin >> ch;
			s |= ((ch ^ 48) << i);
		}
		for(int m = n,U;m <= 15;m++)
		{
			U = (1 << m) - 1;
			for(int S = 0;S <= U;S++)
			{
				if(check(m,S))
				{
					write(m,S);
					cout << '\n';
					return ;
				}
			}
		}
		cout << "Impossible\n";
		return ;
	}
	else if(Case <= 6)
	{
		cin >> n >> k;
		string s;
		cin >> s;
		memset(dp,0x3f,sizeof(dp));
		for(int m = n,x;;m++)
		{
			x = getVal(m);
			if(x > k)
				break;
			dp[x] = m,f[x] = {m,0};
		}
		for(int i = 1;i <= k;i++)
		{
			if(dp[i] != inf)
				continue;
			for(int m = 1,x;;m++)
			{
				x = getVal(m);
				if(x > i)
					break;
				if(dp[i - x] + m + 1 < dp[i])
				{
					dp[i] = dp[i - x] + m + 1;
					f[i] = {m,i - x};
				}
			}
		}
		if(dp[k] == inf)
		{
			cout << "Impossible\n";
			return ;
		}
		int p = k;
		while(p)
		{
			for(int i = 1;i <= f[p].first;i++)
				cout << '0';
			if(f[p].second)
				cout << '1';
			p = f[p].second;
		}
		cout << '\n';
		return ;
	}
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
#ifndef LOCAL
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
#endif
	cin >> Case >> T;
	while(T--)
		Solve();
}
// 30pts