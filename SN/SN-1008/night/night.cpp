//SN-1008 李中易 西安辅轮中学
#include <bits/stdc++.h>
#define int long long
using namespace std;

int opt, T, n, m, a[60], b[60], ans[60];

bool dfs(int now[60], int l, int r)
{
	if(r - l + 1 == m)
	{
		for(int i = 1; i <= m; i++)  if(now[l + i - 1] != b[i])  return false;
		return true;
	}
	int len = n - (r - l + 1) + 1;
	ans[len] = 1;
	now[r + 1] = now[l] ^ now[l+1];
	if(dfs(now, l + 2, r + 1))  return true;
	ans[len] = 2;
	now[l - 1] = now[r] ^ now[r - 1];
	if(dfs(now, l - 1, r - 2))  return true;
	return false;
}

signed main()
{
	freopen("night.in", "r", stdin);
	freopen("nighe.out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin >> opt >> T;
	while(T--)
	{
		cin >> n >> m;
		int l, r;
		l = 20; r = l + n - 1;
		for(int i = l; i <= r; i++)  cin >> a[i];
		for(int i = 1; i <= m; i++)  cin >> b[i];
		if(dfs(a, l, r))
		{
			cout<<"Yes\n";
			for(int i = 1; i <= n - m; i++)  cout << ans[i] <<" ";
			cout << "\n";
		}
		else  cout << "No\n";
	}
	return 0;
} 
