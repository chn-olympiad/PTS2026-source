#include <bits/stdc++.h>
using namespace std;
int n, k;
bool flag;
string s, t;
inline bool check()
{
	string temp = t;
	t = " " + t;
	int m = temp.size(), sum = 0;
	bool equal = false;
	for (int l = 1; l + n - 1 <= m; l++) equal |= (" " + t.substr(l, n) == s);
	if (!equal) 
	{
		t = temp;
		return false;
	}
	for (int l = 1; l <= m; l++)
	{
		bool got = false;
		for (int len = 1; l + len - 1 <= m; len++)
		{
			if (len > n && got) 
			{
				sum++;
				continue;
			}
			if (!got && s[len] < t[l + len - 1]) break;
			if (s[len] != t[l + len - 1]) got = true;
			sum++;
			if (len == n) sum -= !got;
		}
	}
	t = temp;
	return sum == k;
}
inline void dfs(int x)
{
	if (flag) return;
	if (x > 15) return;
	if (check()) 
	{
		cout << t << "\n", flag = true;
		return;
	}
	string temp = t;
	t += '0', dfs(x + 1), t = temp + '1', dfs(x + 1);
}
inline void solveA()
{
	cin >> n >> k, flag = false;
	cin >> s, s = " " + s, t = "";
	dfs(1);
	if (!flag) cout << "Impossible\n";
}
int dp[60][2010][2010], minn[2][2010][2010];
inline void solveB()
{
	cin >> n >> k >> s, s = " " + s;
	memset(dp, 0x3f, sizeof(dp)), memset(minn[n & 1], 0x3f, sizeof(minn[n & 1]));
	dp[n][0][0] = 0;
	for (int j = 0; j <= k; j++) minn[n & 1][j][0] = 0;
	for (int i = n - 1; i >= 1; i--)
	{
		memset(minn[i & 1], 0x3f, sizeof(minn[i & 1]));
		for (int j = 1; i * j <= k; j++)
			for (int sum = i * j; sum <= k; sum++)
				dp[i][j][sum] = min(dp[i][j][sum], minn[(i + 1) & 1][j][sum - i * j] + j + (i == 1) * j);
		for (int sum = 0; sum <= k; sum++)
			for (int j = 1; i * j <= k; j++)
				minn[i & 1][j][sum] = min(dp[i][j][sum], minn[i & 1][j - 1][sum]);
//		for (int j = 1; i * j <= k; j++)
//			for (int sum = i * j; sum <= k; sum++)
//				cout << i << " " << j << " " << sum << " " << dp[i][j][sum] << " " << minn[i & 1][j][sum] << "\n";
	}
	int temp = k;
	for (int i = k / n; i >= 1; i--)
	{
//		cout << i << "\n";
		k -= i * n;
		int flag = 0x3f3f3f3f, id = 0;
		for (int j = 1; j <= k; j++) flag = min(flag, dp[1][j][k]), id = ((flag == dp[1][j][k]) ? j : id);
		if (flag == 0x3f3f3f3f) 
		{
			k += i * n;
			continue;
		}
		vector<int> ans;
		int nowj = id, nowsum = k;
		ans.emplace_back(0), ans.emplace_back(id);
		for (int now = 2; now <= n - 1; now++)
			for (int j = 1; j <= k; j++)
				if (dp[now - 1][nowj][nowsum] == dp[now][j][nowsum - nowj * (now - 1)] + nowj + (now == 2) * nowj)
				{
					nowsum = nowsum - nowj * (now - 1), nowj = j, ans.emplace_back(j);
					break;
				}
		ans.emplace_back(0);
		for (int t = 1; t < n; t++) ans[t] -= ans[t + 1];
		ans[n - 1]--;
		for (int t = 1; t <= n - 1; t++) cout << "0";
		for (int t = 1; t <= i; t++) cout << "0";
		for (int now = n - 1; now >= 1; now--)
			for (int j = 1; j <= ans[now]; j++)
			{
				cout << "1";
				for (int tt = 1; tt <= now; tt++) cout << "0";
			}
		cout << "\n";
		return;
	}
	cout << "Impossible\n";
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c, T;
	cin >> c >> T;
	if (c <= 3) while (T--) solveA();
	else if (c <= 6) while (T--) solveB();
//	else while (T--) solveC();
	return 0;
}
/*
6 1
7 40
0000000
*/
