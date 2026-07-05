#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;
int c, t;
int k, n;
string s, res;
bool f = 0;
inline bool bijiao (string a, string b)
{
	for (int i = 0; i < min(a.size(), b.size()); i++)
	{
		if (a[i] != b[i]) return (a[i] < b[i]);
	}
	return (a.size() < b.size());
}
void dfs (int len, string ans)
{
	if (ans.size() == len)
	{
		bool ok = 0;
		int nn = ans.size();
		int sum = 0;
		for (int i = 0; i < nn; i++)
			if (ans.substr(i, n) == s) ok = 1;
		if (!ok) return ;
		for (int i = 0; i < nn; i++)
		{
			for (int j = 1; j <= ans.size() - i; j++)
			{
				string x = ans.substr(i, j);
				if (bijiao (x, s)) sum++;
			}
		}
		if (sum == k)
		{
			res = ans;
			f = 1; 
		}
		return ;
	}
	if (f) return ;
	dfs (len, ans + "0");
	dfs (len, ans + "1");
}
bool check (string ans, int need)
{
	int nn = ans.size();
	int sum = 0;
	for (int i = 0; i < nn; i++)
	{
		for (int j = 1; j <= ans.size() - i; j++)
		{
			string x = ans.substr(i, j);
			if (bijiao (x, s)) sum++;
		}
	}
	if (sum == need)
		return 1;
	return 0;
}
void dfs2 (string ans, int need)
{
	if ((ans.size() + 1) * ans.size() / 2 > need * 3) return ;
	if (check(ans, need))
	{
		res = ans;
		f = 1;
		return ;
	}
	if (f) return ;
	dfs2 (ans + "0", need);
	dfs2 (ans + "1", need);
}
int main()
{
//	s = "000";
//	cout << check ("1000", 6);
	ios::sync_with_stdio (0), cin.tie (0), cout.tie (0);
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);
	cin >> c >> t;	
	while (t--)
	{
		cin >> n >> k;
		cin >> s;
		bool F1 = 1;
		for (int i = 0; i < n; i++)
		{
			if (s[i] != '0')
			{
				F1 = 0;
				break;
			}
		}
		if (4 <= c && c <= 6)
		{
//			cout << "AA";
			if (n == 1 || ((n + 1) * n / 2) > k) 
			{
				cout << "Impossible\n";
				continue;
			}
//			if (((n + 1) * n / 2) == k) cout << 
			int x = (k + (n - 1) * (n - 2) / 2) / (n - 1);
			if (x * (n - 1) - (n - 1) * (n - 2) / 2 == k)
			{
				for (int i = 1; i <= x; i++) cout << '0';
				cout << "\n"; 
				continue;
			}
			int sum = 0;
			string mi = "";
			int li = 0;
			for (int i = 0; i <= 8; i++)
			{
				sum = (x - i) * (n - 1) - (n - 1) * (n - 2) / 2;
				int need = k - sum;
				res = "", f = 0;
				dfs2 ("1", need);
				if (mi == "") mi = res, li = i;
				if (mi.size() + x - li > res.size() + x - i && res != "") mi = res, li = i;
			}
			for (int i = 1; i <= x - li; i++) cout << "0";
			cout << mi << "\n";
			continue;
		}
		string ans;
		int ok = 0;
		for (int i = 1; i <= 15; i++)
		{
			f = 0;
			dfs (i, "");
			if (f) 
			{
				ok = 1;
				cout << res << "\n";
				break;
			}
		}
		if (!ok) cout << "Impossible\n";
	}
	return 0;
}
/*
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/
