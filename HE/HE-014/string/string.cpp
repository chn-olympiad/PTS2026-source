#include <bits/stdc++.h>
#define ull unsigned long long
using namespace std;
int C, T, n, k;
string s, ans;
bool issubstr(string &s, string &t)
{
	for (int i = 0; i + t.size() - 1 < s.size(); i++)
		if (s.substr(i, t.size()) == t) return true;
	return false;
}
bool DFS(int lim, int dep, string t)
{
	if (dep == lim)
	{
		if (issubstr(t, s))
		{
			int cnt = 0;
			for (int l = 1; l <= dep; l++)
				for (int i = 0; i + l - 1 < dep; i++)
					if (t.substr(i, l) < s) cnt++;
			if (cnt == k)
			{
				ans = t;
				return true;
			}
		}
		return false;
	}
	int r = rand() % 2;
	if (r)
	{
		if (DFS(lim, dep + 1, t + "1") || DFS(lim, dep + 1, t + "0"))
			return true;
	}
	else
		if (DFS(lim, dep + 1, t + "0") || DFS(lim, dep + 1, t + "1"))
			return true;
	return false;
}
int main()
{
	srand(time(nullptr));
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> C >> T;
	while (T--)
	{
		ans = "";
		cin >> n >> k >> s;
		for (int lim = n; lim <= 15; lim++)
			if (DFS(lim, 0, "")) break;
		if (!ans.empty()) cout << ans << endl;
		else cout << "Impossible" << endl;
	}
	return 0;
}
