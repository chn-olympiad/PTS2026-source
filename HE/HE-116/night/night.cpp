#include<bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int N = 300;
int a[N], b[N], t, c, n, m;
bool f = 0;
void dfs(deque<int> p, int od, vector<int> c)
{
	if(f) return ;
	if(p.size() == m)
	{
		for(int i = 0, j = 1;j <= m;i ++, j ++)
			if(p[i] != b[j]) return ;
		cout << "Yes\n";
		for(auto q : c) cout << q << ' ';
		cout << '\n';f = 1;
		return ;
	}
	if(od == 0)
	{
		dfs(p, 1, c);
		dfs(p, 2, c);
	}
	if(od == 1)
	{
		int x = p.front(), y;
		p.pop_front();y = p.front();
		p.pop_front();
		p.push_back(x^y);
		c.push_back(1);
		dfs(p, 1, c);
		dfs(p, 2, c);
	}
	else if(od == 2)
	{
		int x = p.back(), y;
		p.pop_back();y = p.back();
		p.pop_back();
		p.push_front(x^y);
		c.push_back(2);
		dfs(p, 1, c);
		dfs(p, 2, c);
	}
}
int main()
{
	ios::sync_with_stdio(false);cin.tie(0), cout.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	deque<int> s;
	while(t --)
	{
		cin >> n >> m;
		for(int i = 1;i <= n;i ++) cin >> a[i], s.push_back(a[i]);
		for(int i = 1;i <= m;i ++) cin >> b[i];
		vector<int> c;f = 0;
		dfs(s, 0, c);
		if(!f) cout << "No\n";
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
