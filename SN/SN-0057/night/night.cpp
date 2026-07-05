//xianshitieyizhongxue wangzhengqinghe 13891989834 chusan
#include<bits/stdc++.h>
#define fir first
#define sec second
#define mkp make_pair
#define ll long long
#define inf 1000000010
#define infll 4000000000000000010ll
#define mod 998244353
#define maxn 250
using namespace std;
int byx, aqx, n, m, A[maxn + 10];
deque<int> v2, ans;
deque<int> try1(deque<int> vec)
{
	int x = vec.front(); vec.pop_front();
	int y = vec.front(); vec.pop_front();
	vec.push_back(x ^ y); return vec;
}
deque<int> try2(deque<int> vec)
{
	int x = vec.back(); vec.pop_back();
	int y = vec.back(); vec.pop_back();
	vec.push_front(x ^ y); return vec;
}
bool dfs(deque<int> vec)
{
	if (vec.size() == v2.size()) return (vec == v2);
	ans.push_back(1);
	if (dfs(try1(vec))) return 1;
	ans.pop_back();
	ans.push_back(2);
	if (dfs(try2(vec))) return 1;
	ans.pop_back();
	return 0;
}
void init()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
}
void solve()
{
	cin >> n >> m;
	if (m == 1)
	{
		int x = 0;
		for (int i = 1;i <= n;i++)
		{
			int t; cin >> t;
			x ^= t;
		}
		int y; cin >> y;
		if (x == y)
		{
			cout << "Yes\n";
			for (int i = 1;i < n;i++) cout << "1 ";
			cout << "\n";
		}
		else cout << "No\n";
		return;
	}
	if (n <= 16)
	{
		deque<int> v1;
		ans.clear(); v1.clear(); v2.clear();
		while (n--)
		{
			int a; cin >> a;
			v1.push_back(a);
		}
		while (m--)
		{
			int a; cin >> a;
			v2.push_back(a);
		}
		if (dfs(v1))
		{
			cout << "Yes\n";
			for (int i:ans) cout << i << " ";
			cout << "\n";
		}
		else cout << "No\n";
		return;
	}
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	init();
	cin >> byx >> aqx;
	while (aqx--) solve();
	return 0;
}
