#include <iostream>
#include <algorithm>
#include <vector>
#include <deque>
using namespace std;
typedef long long ll;
const int N = 260;
int c, t;
int a[N], b[N];
int n, m;
inline bool check (deque<int> q)
{
	int cnt = 1;
	for (auto it:q)
	{
		if (it != b[cnt++]) return 0;
	}
	return 1;
}
deque<int> q;
vector<int> op;
bool f = 0;
void dfs (int i)
{
	if (i == (n - m + 1))
	{
//		cout << 'A';
		if (check (q))
		{
			cout << "Yes\n";
			for (auto it:op) cout << it << " ";
			cout << "\n"; 
			f = 1;
		}
			return ;
	}
	if (f) return ;
	int a, b;
	a = q.back(), q.pop_back(), b = q.back(), q.pop_back();
	q.push_front(a ^ b);
	op.push_back(2);
	dfs (i + 1);
	op.pop_back();
	q.pop_front();
	q.push_back(b), q.push_back(a);
	a = q.front(), q.pop_front(), b = q.front(), q.pop_front();
	q.push_back(a ^ b);
	op.push_back(1);
	dfs (i + 1);
	op.pop_back();
	q.pop_back();
	q.push_front(b), q.push_front(a);
	 
}
int main()
{
	ios::sync_with_stdio (0), cin.tie (0), cout.tie (0);
	freopen ("night.in", "r", stdin);
	freopen ("night.out", "w", stdout);
	cin >> c >> t;
	while (t--)
	{
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >> b[i];
		if (m == 1)
		{
			int xorsum = 0; 
			for (int i = 1; i <= n; i++)
			{
				xorsum ^= a[i];
			}
			if (xorsum == b[1])
			{
				cout << "Yes\n";
				for (int i = 1; i <= n - m; i++) cout << 1 << " ";
				cout << "\n";
			}else
			{
				cout << "No\n";
			}
			continue;
		}
		while (!q.empty()) q.pop_back();
		for (int i = 1; i <= n; i++) q.push_back(a[i]); 
		dfs (1);
		if (!f)
			cout << "No\n";
		op.clear();
		f = 0;
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
