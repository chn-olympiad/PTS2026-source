#include <bits/stdc++.h>
using namespace std;

int sum;
int c, T, n, k;
string s, t, ans;

bool check()
{
	int i, j, con = 0, cal = 0;
	int m = t.size();
	
	for(i = 0; i < m; i++)
	{
		for(j = 1; i + j <= m; j++)
		{
			string tmp = t.substr(i, j);
			con |= (int)(tmp == s);
			cal += (int)(tmp < s);
		}
	}

	return con & (cal == k);
}

void dfs(int x)
{
	if(x - 1 >= sum) return;

	if(check())
	{
		sum = x - 1;
		ans = t;
		return;
	}

	if(x == 16) return;
	
	string wh = t;
	t += "0";
	dfs(x + 1);
	t = wh + "1";
	dfs(x + 1);
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	cin >> c >> T;
	
	while(T--)
	{
		sum = 1e9, ans = "Impossible";
		t = "";
		cin >> n >> k >> s;
		dfs(1);
		cout << ans << "\n";
	}
	return 0;
}