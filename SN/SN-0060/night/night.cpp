//´ò¸ö±©Á¦
#include<bits/stdc++.h>

using namespace std;

#define N 255
#define int long long

int n, m, a[N], b[N];
deque<int> q;

signed main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t;
	cin >> c >> t;
	while(t--)
	{
		cin >> n >> m;
		for(int i = 1; i <= n; i++)cin >> a[i];
		for(int i = 1; i <= m; i++)cin >> b[i];
		if(m == 1)
		{
			int sum = 0;
			for(int i = 1; i <= n; i++)sum ^= a[i];
			if(sum == b[1])
			{
				cout << "Yes\n";
				for(int i = 1; i <= n - 1; i++)cout << "1 ";
				cout << "\n"; 
			}
			else cout << "No\n";
			continue;
		}
		int ff = 0;
		for(int sta = 0; sta < (1 << n - m); sta++)
		{
			q.clear();
			for(int i = 1; i <= n; i++)q.push_back(a[i]);
			for(int i = 1; i <= n - m; i++)
				if(!(sta >> i - 1 & 1))
				{
					int x = q.front(); q.pop_front();
					int y = q.front(); q.pop_front();
					q.push_back(x ^ y);
				}
				else
				{
					int x = q.back(); q.pop_back();
					int y = q.back(); q.pop_back();
					q.push_front(x ^ y); 
				}
			int flag = 1;
			for(int i = 1; i <= m; i++)
			{
				int x = q.front(); q.pop_front();
				if(x != b[i])flag = 0;
			}
			if(flag)
			{
				cout << "Yes\n";
				for(int i = 1; i <= n - m; i++)
					if(!(sta >> i - 1 & 1))cout << "1 ";
					else cout << "2 ";
				cout << "\n";
				ff = 1; break;
			}
		}
		if(!ff)cout << "No\n";
	}
	return 0;
} 
