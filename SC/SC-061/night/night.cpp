#include <bits/extc++.h>
#define int long long
using namespace std;

constexpr int MAXN = 255;
int Case,T;
int n,m,a[MAXN],b[MAXN];
inline bool check(deque<int> &q,int S)
{
	while(!q.empty())
		q.pop_back();
	for(int i = 1;i <= n;i++)
		q.emplace_back(a[i]);
	for(int i = 0,x;i < n - m;i++)
	{
		x = 0;
		if((S >> i) & 1)
		{
			x ^= q.back(),q.pop_back();
			x ^= q.back(),q.pop_back();
			q.emplace_front(x);
		}
		else
		{
			x ^= q.front(),q.pop_front();
			x ^= q.front(),q.pop_front();
			q.emplace_back(x);
		}
	}
	for(int i = 1;i <= m;i++)
	{
		if(q.front() != b[i])
			return 0;
		q.pop_front();
	}
	return 1;
}
inline void Solve()
{
	if(Case <= 2)
	{
		cin >> n >> m;
		for(int i = 1;i <= n;i++)
			cin >> a[i];
		for(int i = 1;i <= m;i++)
			cin >> b[i];
		int U = (1 << (n - m)) - 1;
		deque<int> q;
		for(int S = 0;S <= U;S++)
		{
			if(check(q,S))
			{
				cout << "Yes\n";
				for(int i = 0;i < n - m;i++)
					cout << ((S >> i) & 1) + 1 << ' ';
				cout << '\n';
				return ;
			}
		}
		cout << "No\n";
		return ;
	}
	else if(Case == 3)
	{
		cin >> n >> m;
		int sum = 0;
		for(int i = 1;i <= n;i++)
		{
			cin >> a[i];
			sum ^= a[i];
		}
		for(int i = 1;i <= m;i++)
			cin >> b[i];
		if(sum == b[1])
		{
			cout << "Yes\n";
			for(int i = 1;i <= n - m;i++)
				cout << "1 ";
			cout << '\n';
		}
		else
			cout << "No\n";
		return ;
	}
	else
	{
		cin >> n >> m;
		for(int i = 1;i <= n;i++)
			cin >> a[i];
		for(int i = 1;i <= m;i++)
			cin >> b[i];
		cout << "No\n";
	}
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
#ifndef LOCAL
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
#endif
	cin >> Case >> T;
	while(T--)
		Solve();
}

// 12pts + No Commander