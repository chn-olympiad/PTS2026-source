#include <bits/stdc++.h>

using namespace std;

#define int long long

inline int read ()
{
	int x = 0, w = 1;
	char ch = getchar ();
	while (ch < '0' || ch > '9')
		w = (ch == '-' ? -1 : w), ch = getchar ();
	while (ch >= '0' && ch <= '9')
		x = (x << 3) + (x << 1) + (ch ^ 48), ch = getchar ();
	return x * w;
}

const int N = 1e5 + 7;

int T, n, k;

string s;

signed main ()
{
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);
	read (), T = read ();
	while (T --)
	{
		n = read (), k = read ();
		cin >> s;
		if (s == "0")
		{
			cout << "Impossible\n";
			continue;
		}
		bool flag = 0;
		for (int len = 0; len + n <= 15 && !flag; ++ len)
		{
			for (int len1 = 0, len2 = len - len1 - n; len2 >= 0 && !flag; ++ len1, --len2)
				for (int s1 = 0; s1 < (1 << len1) && !flag; ++ s1)
					for (int s2 = 0; s2 < (1 << len2) && !flag; ++ s2)
					{
						string tmp = "", t = "";
						int sum = 0;
						for (int i = 0; i < len1; ++ i)
							t += (s1 & (1 << i)) ? '1' : '0';
						t += s;
						for (int i = 0; i < len2; ++ i)
							t += (s2 & (1 << i)) ? '1' : '0';
						for (int l = 0; l < len; ++ l)
						{
							tmp = "";
							for (int r = l; r < len; ++ r)
							{
								tmp += t[r];
								if (tmp < s)
									++ sum;
							}	
						}
						if (sum == k)
						{
							flag = 1;
							cout << t << '\n';
							break;					
						}
					}
		}
		if (!flag)
			cout << "Impossible\n";
	}
	return 0;
}
