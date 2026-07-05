#include <bits/stdc++.h>
using namespace std;

const int N = 250;
int a[N], b[N];
int c, T, n, m;
vector <int> vec;

int dfs(int x)
{
	int i;
	
	if(x == n - m + 1)
	{
		for(i = 1; i <= m; i++)
			if(a[i] != b[i])
				return 0;
		
		cout << "Yes\n";
		for(i = 0; i < vec.size(); i++)
			cout << vec[i] << " ";
		cout << "\n";

		return 1;
	}
	
	int t[N];
	for(i = 1; i <= n - x + 1; i++)
		t[i] = a[i];

	for(i = 3; i <= n - x + 1; i++)
		a[i - 2] = t[i];
	a[n - x] = t[1] ^ t[2];
	vec.push_back(1);
	if(dfs(x + 1)) return 1;
	
	for(i = 1; i <= n - x - 1; i++)
		a[i + 1] = t[i];
	a[1] = t[n - x] ^ t[n - x + 1];
	vec[(int)vec.size() - 1] = 2;
	if(dfs(x + 1)) return 1;
	
	return 0;
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	int i, j;
	cin >> c >> T;
	
	while(T--)
	{
		int p1, p2, git = 0;
		vec.clear();
		cin >> n >> m;
		
		for(i = 1; i <= n; i++)
			cin >> a[i], git ^= a[i];
		for(i = 1; i <= m; i++)
			cin >> b[i];
		
		if(m == 1)
		{
			if(git == b[1])
			{
				cout << "Yes\n";
				for(i = 1; i < n; i++) cout << "1 ";
				cout << "\n";
			}
			else
				cout << "No\n";
		}
		else
			if(dfs(1) == 0)
				cout << "No\n";
	}
	return 0;
}