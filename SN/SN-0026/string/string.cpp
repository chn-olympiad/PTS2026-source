// string

#include <bits/stdc++.h>

#define int long long

#define endl '\n'

using namespace std;

const int N = 205;
const int K = 3005;

int c, T, n, k;
string s;

namespace subtask_1
{
	inline string calc(int i, int j)
	{
		string t;
		for (int k = 0; k < i; k ++)
			t += ((j >> k) & 1) + '0';
		return t;
	}
	
	inline bool chek_1(string t)
	{
		for (int i = 0; i + n <= t.length(); i ++)
			if (s == t.substr(i, n))
				return 1;
		return 0;
	}
	
	inline bool chek_2(string t)
	{
		int cnt = 0;
		for (int i = 0; i < t.length(); i ++)
			for (int j = i; j < t.length(); j ++)
				cnt += (t.substr(i, j - i + 1) < s);
		return  cnt == k;		
	}
	
	inline bool chek() { return n <= 15; }
	inline void main()
	{
		for (int i = n; i <= 15; i ++)
			for (int j = 0; j < (1ll << i); j ++)
			{
				string t = calc(i, j);
				if (chek_1(t) == 0) continue;
				if (chek_2(t) == 0) continue;
				cout << t << endl;
				return;
			}
		cout << "Impossible" << endl;
		return;
	}
}

//int f[K];

//namespace subtask_2
//{
//	inline bool chek()
//	{
//		for (int i = 0; i < n; i ++)
//			if (s[i] == '1')
//				return 0;
//		return 1;
//	}
//	
//	inline void main()
//	{
//		int t = (n + 1) * n / 2 - 1;
//		if (k < t)
//		{
//			cout << "Impossible" << endl;
//			return;
//		}
//		if (k == t)
//		{
//			cout << s << endl;
//			return;
//		}
//		
//	}
//}

inline void init()
{
	cin >> n >> k >> s;
}

inline void work()
{
	if (subtask_1::chek()) return subtask_1::main();
//	if (subtask_2::chek()) return subtask_2::main();
	
}

signed main()
{
	freopen("string.in" , "r", stdin);
	freopen("string.out", "w", stdout);
	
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
