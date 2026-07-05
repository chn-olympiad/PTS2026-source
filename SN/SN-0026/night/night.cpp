// night

#include <bits/stdc++.h>

#define int long long

#define endl '\n'

using namespace std;

const int N = 255;

int c, T, n, m;
int a[N], b[N];

namespace subtask_1
{
	deque <int> dque;
	
	inline bool judg()
	{
		for (int i = 1; i <= m; i ++)
		{
			int x = dque.front();
			if (x != b[i])
				return 0;
			dque.pop_front();
		}
	}
	
	inline bool chek() { return n - m <= 16; }
	inline void main()
	{
		for (int s = 0; s < 1ll << (n - m); s ++)
		{
			dque.clear();
			for (int i = 1; i <= n; i ++)
				dque.push_back(a[i]);
			for (int i = 1; i <= n - m; i ++)
			{
				if (((s >> i - 1) & 1) == 0)
				{
					int x = dque.front(); dque.pop_front();
					int y = dque.front(); dque.pop_front();
					dque.push_back(x ^ y);
				}
				if (((s >> i - 1) & 1) == 1)
				{
					int x = dque.back(); dque.pop_back();
					int y = dque.back(); dque.pop_back();
					dque.push_front(x ^ y);
				}
			}
			if (judg())
			{
				cout << "Yes" << endl;
				for (int i = 1; i <= n - m; i ++)
					cout << (((s >> i - 1) & 1) + 1) << " ";
				cout << endl;
				return;
			}
		}
		cout << "No" << endl;
	}
}

namespace subtask_2
{
	inline bool chek() { return m == 1; }
	inline void main()
	{
		int sum = 0;
		for (int i = 1; i <= n; i ++)
			sum ^= a[i];
		if (sum != b[1])
		{
			cout << "No" << endl;
			return;
		}
		cout << "Yes" << endl;
		for (int i = 1; i <= n - m; i ++)
			cout << 1 << " ";
		cout << endl;
	}
}

inline void init()
{
	cin >> n >> m;
	for (int i = 1; i <= n; i ++) cin >> a[i];
	for (int i = 1; i <= m; i ++) cin >> b[i];
}

inline bool work_1()
{
	for (int i = 1; i <= m; i ++)
		if (a[i] != b[i])
			return 0;
	return 1;
}

inline void work()
{
	if (subtask_2::chek()) return subtask_2::main();
	if (subtask_1::chek()) return subtask_1::main();
	if (n == m && work_1())
	{
		cout << "Yes" << endl;
		cout << endl;
	}
	else
		cout << "No" << endl;
}

signed main()
{
	freopen("night.in" , "r", stdin);
	freopen("night.out", "w", stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	
	cin >> c >> T;
	while (T --)
	{
		init();
		work();
	}
	
	return 0;
}
