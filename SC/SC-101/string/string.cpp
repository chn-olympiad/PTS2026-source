#include<bits/stdc++.h>
using namespace std;
const int N = 55;
int n, k, a, s[55], res[55], ans[55], mn = INT_MAX;

inline void dfs(int t, int len, int v)
{
	if(len < mn && v == 0)
	{
		mn = len;
		for(int i = 0; i <= n - 2; i++) ans[i] = res[i];
		return;
	}
	if(t < 1) return;
	for(int i = 1; i * s[t] <= v; i++)
	{
		if(len + i * t + 1 >= mn) break;
		res[t] = i;
		dfs(t - 1, len + i * t + i, v - i * s[t]);
	}
	res[t] = 0;
	dfs(t - 1, len, v);
}

signed main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios :: sync_with_stdio(0); cin.tie(0);
	int st, T;
	cin >> st >> T;
	s[1] = 1;
	for(int i = 1; i <= 50; i++) s[i] = s[i - 1] + i;
	while(T--)
	{
		memset(ans, 0, sizeof ans);
		mn = INT_MAX;
		cin >> n >> k;
		string nonusestr;
		cin >> nonusestr;
		if(n == 1) {cout << "Impossible" << '\n'; continue;}
		for(int i = (k + s[n - 2]) / (n - 1); i >= max(n - 1, (k + s[n - 2]) / (n - 1) / 2); i--)
		{
//			cout << i << '\n';
			res[0] = i;
			dfs(n - 2, i, k - (n - 1) * i + s[n - 2]);
		}
		if(mn == INT_MAX) {cout << "Impossible" << '\n'; continue;}
		if(ans[0]) for(int i = 1; i <= ans[0]; i++) cout << '0';
		for(int i = n - 2; i >= 1; i--)
		{
			if(ans[i])
			{
				for(int j = 1; j <= ans[i]; j++)
				{
					cout << '1';
					for(int o = 1; o <= i; o++) cout <<'0';
				}
			}
		}
		cout << '\n';
	}
	return 0;
}