#include<bits/stdc++.h>
typedef int int32;
// #define int long long
using namespace std;
const int N = 5e3 + 5;
int c, t, n, k;
string s, s1;
bool work(char cc = '1')
{
	int cnt = 0;
	for (auto& c : s)
		cnt += c == cc;
	return !cnt;
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	while (t--)
	{
		cin >> n >> k >> s;
		s1 = "Impossible";
		// int kk = k;
		for (int i = 0; i < n; i++)
			for (int j = i; j < n; j++)
				if (s > s.substr(i, j - i + 1))
					k--;
		if (k < 0)
			cout << "Impossible\n";
		else if (!k)
			cout << s << '\n';
		else if (s == "0")
			cout << "Impossible\n";
		// else if (s == "1" && k == 1)
		// 	cout << "10\n";
		else if (work())
		{
			s1 = s;
			s1 += string(k / (s.size() - 1),
				'0');
			k %= n - 1;
			while (k)
			{
				int tmp = k * 2, l = 0,
					r = n;
				while (l + 1 < r)
				{
					int mid = (l + r) >> 1;
					if (mid * (mid + 1) <= tmp)
						l = mid;
					else
						r = mid;
				}
				k -= l * (l + 1) / 2;
				s1 += '1';
				s1 += string(l, '0');
			}
			cout << s1;
			cout << '\n';
		}
		// else
		// 	cout << "Impossible\n";
		// else
		// {
		// 	int kk = k % (n + 1);
		// 	s1 = "";
		// 	while (kk)
		// 	{
		// 		int tmp = kk * 2, l = 0,
		// 			r = n + 2;
		// 		while (l + 1 < r)
		// 		{
		// 			int mid = (l + r) >> 1;
		// 			if (mid * (mid + n) <= tmp)
		// 				l = mid;
		// 			else
		// 				r = mid;
		// 		}
		// 		// cerr << l << ' ' << tmp << '\n';
		// 		kk -= l * (l + n) / 2;
		// 		s1 += string(l - 1, '0');
		// 		s1 += '1';
		// 	}
		// 	// cerr << k << ' ' << n << ' ' << s << '\n';
		// 	s1 += string(k / (n + 1),
		// 		'0');
		// 	s1 += s;
		// 	cout << s1;
		// 	cout << '\n';
		// }
		// else if (work('0'))
		// {

		// }
		else
		{
			queue<pair<int, string>>q;
			q.push({ k,s });
			while (!q.empty())
			{
				int x = q.front().first;
				string t = q.front().second;
				q.pop();
				if (!x)
				{
					s1 = t;
					break;
				}
				if (t.size() - s.size() >= k / n + 16)
					break;
				if (x < 0)
					continue;
				int tmp = s > "0";
				for (int i = 0; i < t.size(); i++)
					if (s > '0' + t.substr(0, i + 1))
						tmp++;
					else
						break;
				if (tmp <= x && tmp)
					q.push({ x - tmp,'0' + t });
				tmp = s > "1";
				for (int i = 0; i < t.size(); i++)
					if (s > '1' + t.substr(0, i + 1))
						tmp++;
					else
						break;
				if (tmp <= x && tmp)
					q.push({ x - tmp,'1' + t });
				tmp = s > "0";
				for (int i = 0; i < t.size(); i++)
					if (s > t.substr(i) + '0')
						tmp++;
				if (tmp <= x && tmp)
					q.push({ x - tmp,t + '0' });
				tmp = s > "1";
				for (int i = 0; i < t.size(); i++)
					if (s > t.substr(i) + '1')
						tmp++;
				if (tmp <= x && tmp)
					q.push({ x - tmp,t + '1' });
			}
			cout << s1 << '\n';
		}//*/
	}
	return 0;
}