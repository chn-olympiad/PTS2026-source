#include <iostream>
#include <deque>
using namespace std;
#define int long long

const int N = 3e2 + 10;
int n,m,a[N],b[N],cid,t,p[N];
bool flag;

inline bool check()
{
	deque <int> q;
	while (!q.empty()) q.pop_front();
	for(int i = 1;i <= n;i ++) q.push_back(a[i]);
	for(int i = 1;i <= n - m;i ++)
	{
		if (p[i] == 1)
		{
			int x = q.front();
			q.pop_front();
			x ^= q.front();
			q.pop_front();
			q.push_back(x);
		}
		else
		{
			int x = q.back();
			q.pop_back();
			x ^= q.back();
			q.pop_back();
			q.push_front(x);
		}
	}
	for(int i = 1;i <= m;i ++)
	{
		if (q.front() != b[i]) return 0;
		q.pop_front();
	}
	return 1;
}

inline void dfs(int step)
{
	if (step > n - m)
	{
		flag = check();
		return ;
	}
	p[step] = 1;
	dfs(step + 1);
	if (flag) return ;
	p[step] = 2;
	dfs(step + 1);
	if (flag) return ;
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin >> cid >> t;
	while (t --)
	{
		cin >> n >> m;
		for(int i = 1;i <= n;i ++) cin >> a[i];
		for(int i = 1;i <= m;i ++) cin >> b[i];
		if (cid <= 2)
		{
			flag = 0;
			dfs(1);
			if (!flag) cout << "No" << endl;
			else
			{	
				cout << "Yes" << endl;
				for(int i = 1;i <= n - m;i ++) cout << p[i] << ' ';
				cout << endl;
			}
			continue;
		}
		if (cid == 3)
		{
			int res = 0;
			for(int i = 1;i <= n;i ++) res ^= a[i];
			if (res == b[1])
			{
				cout << "Yes" << endl;
				for(int i = 1;i <= n - m;i ++) cout << 1 << ' ';
				cout << endl;
			}
			else cout << "No" << endl;
			continue;
		}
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






