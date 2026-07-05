#include <bits/stdc++.h>
using namespace std;
const int N = 201;
int C, T, n, m, a[N], b[N];
deque<int> q;
vector<int> ans;
bool DFS(int dep)
{
	if (dep > n - m)
	{
		for (int i = 1; i <= m; i++)
			if (q[i - 1] != b[i])
				return false;
		return true;
	}
	int r = rand() % 2;
	r = 1;
	if (r)
	{
		int a = q.front();
		q.pop_front();
		int b = q.front();
		q.pop_front();
		q.push_back(a ^ b);
		ans.push_back(1);
		if (DFS(dep + 1)) return true;
		ans.pop_back();
		q.pop_back();
		q.push_front(b);
		q.push_front(a);
		a = q.back();
		q.pop_back();
		b = q.back();
		q.pop_back();
		q.push_front(a ^ b);
		ans.push_back(2);
		if (DFS(dep + 1)) return true;
		ans.pop_back();
		q.pop_front();
		q.push_back(b);
		q.push_back(a);
	}
	else
	{
		q.push_front(q[0] ^ q[1]);
		q.pop_back();
		q.pop_back();
		ans.push_back(2);
		if (DFS(dep + 1)) return true;
		ans.pop_back();
		q.push_back(q[0] ^ q[1]);
		q.pop_front();
		q.pop_front();
		ans.push_back(2);
		if (DFS(dep + 1)) return true;
		ans.pop_back();
	}
	return false;
}
int main()
{
	srand(time(nullptr));
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> C >> T;
	while (T--)
	{
		q.clear();
		ans.clear();
		cin >> n >> m;
		for (int i = 1; i <= n; i++)
		{
			cin >> a[i];
			q.push_back(a[i]);
		}
		for (int i = 1; i <= m; i++)
			cin >> b[i];
		bool flag = DFS(1);
		cout << (flag ? "Yes" : "No") << endl;
		if (flag)
		{
			for (int i: ans)
				cout << i << ' ';
			cout << endl;
		}
	}
	return 0;
}
