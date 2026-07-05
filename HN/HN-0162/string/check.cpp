#include<bits/stdc++.h>
typedef int int32;
#define int long long
using namespace std;
const int N = 5e3 + 5;
ifstream f1("string.in");
ifstream f2("string.out");
ifstream f3("string.ans");
int c, t;
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	f1 >> c >> t;
	while (t--)
	{
		int n, k;
		string s, t, s1;
		f1 >> n >> k >> s;
		f2 >> t;
		f3 >> s1;
		if (t == s1)
			continue;
		n = t.size();
		for (int i = 0; i < n; i++)
			for (int j = i; j < n; j++)
				if (s > t.substr(i, j - i + 1))
					k--;
		if (k)
		{
			cout << ::t << ' ' << t << '\n';
			return k;
		}
	}
	return 0;
}