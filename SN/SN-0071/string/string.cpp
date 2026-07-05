#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
const int N = 20;
int c, t, n, k, cnt;
string s, ans;
char arr[N];
void check(int len)
{
	bool same = false;
	int tot = 0;
	for(int l = 1; l <= len; l ++)
	{
		for(int r = l; r <= len; r ++)
		{
			string res = "";
			for(int now = l; now <= r; now ++) res = res + arr[now];
			if(res == s) same = true;
			if(res < s) tot ++;
		}
	}
	if(same == true)
	{
		if(tot == k)
		{
			string res = "";
			for(int now = 1; now <= len; now ++) res = res + arr[now];
			if(res < ans) ans = res;
		}
	}
}
void dfs(int x, int limit)
{
	if(x > limit)
	{
		check(x - 1);
		return;
	}
	arr[x] = '1';
	dfs(x + 1, limit);
	arr[x] = '0';
	dfs(x + 1, limit);
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	while(t --)
	{
		cin >> n >> k >> s;
		cnt = 100;
		ans = "Impossible";
		for(int tt = n; tt <= 15; tt ++) dfs(1, tt);
		cout << ans << endl;
	}
	return 0;
}
