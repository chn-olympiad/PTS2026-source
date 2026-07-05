#include<bits/stdc++.h>
typedef int int32;
#define int long long
using namespace std;
vector<pair<int, int>>a(3e4);
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	srand(time(0));
	freopen("perm3.in", "w", stdout);
	cout << "0 1\n30000\n";
	int l = 0, r = 3e4 - 1, cnt = r;
	while (l < r)
	{
		a[l] = { rand(),cnt-- };
		a[r] = { rand(),cnt-- };
		l++;
		r--;
	}
	for (int i = 0; i < 30000; i++)
		cout << a[i].second << ' ';
	cout.flush();
	fclose(stdout);
	freopen("perm4.in", "w", stdout);
	cout << "0 1\n30000\n";
	sort(a.begin(), a.begin() + 1.4e4);
	sort(a.rbegin(), a.rbegin() + 1.4e4);
	for (int i = 0; i < 30000; i++)
		cout << a[i].second << ' ';
	// for (int i = 0; i < 30000; i++)
	// 	a.push_back(i);
	// for (int i = 0; i < 30000; i++)
	// {
	// 	int tmp = rand() % a.size();
	// 	cout << a[tmp] << ' ';
	// 	a.erase(a.begin() + tmp);
	// }
	return 0;
}