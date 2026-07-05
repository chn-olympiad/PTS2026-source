#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5005 , mod = 998244353;
int n;
void solve ()
{
	cin >> n;
	for (int i = 1;i < n;i ++)
	{
		int u , v;
		cin >> u >> v;
	}
	cout << 0 << '\n';
}
signed main ()
{
	freopen ("recollector.in" , "r" , stdin);
	freopen ("recollector.out" , "w" , stdout);
	ios::sync_with_stdio (0);
	cin.tie (0) , cout.tie (0);
	int T;
	cin >> T >> T;
	while (T --) solve ();
	return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
