//tieyizhong tangyveyang 28103124 SN-0061
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
#define pi pair <int , int>
#define pl pair <ll , ll>
int c , t , n , k;
char ch[505] , ch2[20];
bool sf;
il void pd (int len)
{
	int cnt = 0;
	for (int i = 1;i <= len;i ++)
		for (int j = i;j <= len;j ++)
		{
			int s = 0;
			for (int k = 1;k <= min (n , j - i + 1);k ++)
				if (ch[k] > ch2[i + k - 1])
				{
					s = 1;
					break;
				}
				else if (ch[k] < ch2[i + k - 1])
				{
					s = - 1;
					break;
				}
			if (s == 0 && n > j - i + 1) cnt ++;
			if (s == 1) cnt ++;
		}
	if (cnt == k)
	{
		sf = 0;
		for (int i = 1;i <= len;i ++) cout << ch2[i];
		cout << "\n";
	}
}
il void dfs (int len)
{
	if (len > 15) return ;
	for (int i = 0;i <= len - n;i ++)
		for (int j = 0;j < (1 << (len - n));j ++)
			if (sf)
			{
				for (int k = 1;k <= len - n;k ++)
					if (k <= i) ch2[k] = ((j >> (k - 1)) & 1) + '0';
					else ch2[k + n] = ((j >> (k - 1)) & 1) + '0';
				for (int k = 1;k <= n;k ++) ch2[k + i] = ch[k];
				pd (len);
			}
	if (sf) dfs (len + 1);
}
signed main ()
{
	freopen ("string2.in" , "r" , stdin);
	freopen ("string.out" , "w" , stdout);
	ios :: sync_with_stdio (false);
	cin.tie (0);
	cout.tie (0);
	cin >> c >> t;
	while (t --)
	{
		cin >> n >> k;
		sf = 1;
		for (int i = 1;i <= n;i ++) cin >> ch[i];
		if (c <= 3)
		{
			dfs (n);
			if (sf) cout << "Impossible\n";
		}
		else if (c <= 6)
		{
			int l = n * (n + 1) / 2 - 1 , y = n - 1;
			if (k < l) cout << "Impossible";
			else
			{
				k -= l;
				int ty = k / y;
				k -= ty * y;
				for (int i = 1;i <= ty + n;i ++) cout << 0;
				for (int i = n;i >= 1;i --)
				{
					int tyy = i * (i + 1) / 2;
					for (int j = 1;j <= k / tyy;j ++)
					{
						cout << 1;
						for (int l = 1;l <= i;l ++) cout << 0;
					}
					k -= k / tyy * tyy;
				}
			}
			cout << "\n";
		}
		else cout << "Impossible\n";
	}
	return 0;
}
