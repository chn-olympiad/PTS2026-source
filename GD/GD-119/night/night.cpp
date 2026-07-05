#include<bits/stdc++.h>
#define int long long
#define vc vector
#define psbk push_back
using namespace std;
int testid, n, m;
deque<int> a, b;
vc<int> op;
bool srh()
{
	if(a.size() == b.size())
	{
		if(a == b)
		{
			cout << "Yes\n";
			for(int i : op)
			{
				cout << i << ' ';
			}
			cout << endl;
			return 1;
		}
		return 0;
	}
	int t1 = a.front(), t2;
	a.pop_front();
	t2 = a.front();
	a.pop_front();
	a.psbk(t1 ^ t2);
	op.psbk(1);
	if(srh())
	{
		a.pop_back();
		a.push_front(t2);
		a.push_front(t1);
		op.pop_back();
		return 1;
	}
	a.pop_back();
	a.push_front(t2);
	a.push_front(t1);
	t1 = a.back();
	a.pop_back();
	t2 = a.back();
	a.pop_back();
	a.push_front(t1 ^ t2);
	op.back() = 2;
	if(srh())
	{
		a.pop_front();
		a.psbk(t2);
		a.psbk(t1);
		op.pop_back();
		return 1;
	}
	a.pop_front();
	a.psbk(t2);
	a.psbk(t1);
	op.pop_back();
	return 0;
}
void solve()
{
	cin >> n >> m;
	a = deque<int>(n); b = deque<int>(m);
	for(int& i : a)
	{
		cin >> i;
	}
	for(int& i : b)
	{
		cin >> i;
	}
	if(!srh())
	{
		cout << "No\n";
	}
}
signed main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int tt;
	cin >> testid >> tt;
	while(tt--)
	{
		solve();
	}
	return 0;
}
