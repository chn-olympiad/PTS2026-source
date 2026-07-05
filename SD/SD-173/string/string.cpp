#include <iostream>
#include <string>
#include <cstdio>
using namespace std;
long long c, t, n, k, len, anslen;
char s[205], mk[20], ans[20];
bool cmp(int l, int r)
{
	for (int i = 0;i <= r - l;i++)
	{
		if (mk[l + i] > s[1 + i])
		{
			return 0;
		}
		if (mk[l + i] < s[1 + i])
		{
			return 1;
		}
	}
	if (r - l + 1 < n)
	{
		return 1;
	}
	return 0;
}
bool check(int len)
{
	bool flag = 1;
	for (int i = 1;i <= len - n + 1;i++)
	{
		bool nflag = 1;
		for (int j = 0;j < n;j++)
		{
			if (s[1 + j] - mk[i + j])
			{
				nflag = 0;
				break;
			}
		}
		if (nflag)
		{
			flag = 0;
			break;
		}
	}
	if (flag)
	{
		return 0;
	}
	int nowk = 0;
	for (int l = 1;l <= len;l++)
	{
		for (int r = l;r <= len;r++)
		{
			nowk += cmp(l, r);
		}
	}
	return nowk == k;
}
void dfs(int nowi)
{
	if (nowi >= n && nowi <= anslen && check(nowi - 1))
	{
		anslen = nowi - 1;
		for (int i = 1;i < nowi;i++)
		{
			ans[i] = mk[i];
		}
	}
	if (nowi == 16)
	{
		return;
	}
	mk[nowi] = '0';
	dfs(nowi + 1);
	mk[nowi] = '1';
	dfs(nowi + 1);
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	while (t--)
	{
		cin >> n >> k >> (s + 1);
//		if (c >= 1 && c <= 3)//15pts
//		{
			anslen = 114514;
			dfs(1);
			if (anslen == 114514)
			{
				cout << "Impossible\n";
			}
			else
			{
				for (int i = 1;i <= anslen;i++)
				{
					cout << ans[i];
				}
				cout << "\n";
			}
//		}
//		else if (c >= 4 && c <= 6)
//		{
//			
//		}
//		else if (c >= 7 && c <= 9)
//		{
//			
//		}
	}
	return 0;
}
