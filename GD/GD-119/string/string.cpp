#include<bits/stdc++.h>
#define int long long
#define vc vector
#define psbk push_back
#define fst first
#define scd second
using namespace std;
typedef pair<int, int> pii;
int testid, n, k, dp[2005][2];
pair<int, pii> pre[2005][2];
string s, t;
bool chk()
{
	int cnt = 0;
	bool fg = 0;
	for(int i=1;i<=t.size();i++)
	{
		for(int j=0;j+i<=t.size();j++)
		{
			string p = t.substr(j, i);
			fg |= (i == s.size() && p == s);
			cnt += (p < s);
			if(cnt > k)
			{
				return 0;
			}
		}
	}
	return fg && (cnt == k);
}
bool srh(int x, int len)
{
	if(x == len)
	{
		if(chk())
		{
			cout << t << endl;
			return 1;
		}
		return 0;
	}
	t += '0';
	if(srh(x + 1, len))
	{
		t.pop_back();
		return 1;
	}
	t.back() = '1';
	if(srh(x + 1, len))
	{
		t.pop_back();
		return 1;
	}
	t.pop_back();
	return 0;
}
void solve()
{
	cin >> n >> k >> s;
	if(testid == 4 || testid == 5 || testid == 6)
	{
		if(n == 1)
		{
			cout << "Impossible\n";
		}
		else
		{
			for(int i=1;i<=k;i++)
			{
				dp[i][0] = dp[i][1] = 1e18;
				for(int j=1;;j++)
				{
					int t = (2 * j - min(j, n - 1) + 1) * min(j, n - 1) / 2;
					if(t > i)
					{
						break;
					}
					if(j < n)
					{
						if(dp[i - t][0] + j + 1 < dp[i][0])
						{
							dp[i][0] = dp[i - t][0] + j + 1;
							pre[i][0] = {j, {i - t, 0}};
						}
						if(dp[i - t][1] + j + 1 < dp[i][1])
						{
							dp[i][1] = dp[i - t][1] + j + 1;
							pre[i][1] = {j, {i - t, 1}};
						}
					}
					else
					{
						if(dp[i - t][0] + j + 1 < dp[i][1])
						{
							dp[i][1] = dp[i - t][0] + j + 1;
							pre[i][1] = {j, {i - t, 0}};
						}
						if(dp[i - t][1] + j + 1 < dp[i][1])
						{
							dp[i][1] = dp[i - t][1] + j + 1;
							pre[i][1] = {j, {i - t, 1}};
						}
					}
				}
			}
			if(dp[k][1] > 1e17)
			{
				cout << "Impossible\n";
			}
			else
			{
				int x = k;
				bool y = 1;
				while(1)
				{
					for(int i=1;i<=pre[x][y].fst;i++)
					{
						cout << 0;
					}
					if(!pre[x][y].scd.fst)
					{
						break;
					}
					cout << 1;
					pii t = pre[x][y].scd;
					x = t.fst;
					y = t.scd;
				}
				cout << endl;
			}
		}
		return;
	}
	for(int i=s.size();i<=15;i++)
	{
		if(srh(0, i))
		{
			return;
		}
	}
	cout << "Impossible\n";
}
signed main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	dp[0][0] = 0; dp[0][1] = 1e18;
	int tt;
	cin >> testid >> tt;
	while(tt--)
	{
		solve();
	}
	return 0;
}
