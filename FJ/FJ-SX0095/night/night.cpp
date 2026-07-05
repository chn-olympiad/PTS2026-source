#include<bits/stdc++.h>
using namespace std;
const int N = 260;
int c, T;
int n, m;
int a[N], b[N];
int p[N], t[N];
int hh, tt, vis;
void check()
{
	for(int i = 0;i < n;i ++) t[i] = a[i];
	tt = n - 1;hh = 0;
	for(int i = 0;i < n - m;i ++)
	{
		if(p[i] == 1) t[(tt + 1) % 251] = t[hh] ^ t[(hh + 1) % 251], hh = (hh + 2) % 251, tt = (tt + 1) % 251;
		if(p[i] == 2) t[(hh - 1 + 251) % 251] = t[tt] ^ t[(tt - 1 + 251) % 251], hh = (hh - 1 + 251) % 251, tt = (tt - 2 + 251) % 251;
	}
	int f = 1;
	for(int i = 0,j = hh;i < m;i ++)
	{
		if(b[i] != t[j])
		{
			f = 0;
			break;
		}
		j = (j + 1) % 251;
	}
	if(f == 1)
	{
		puts("Yes");
		for(int i = 0;i < n - m;i ++) cout << p[i] << " ";
		cout << endl;
		vis = 1;
		return ;
	}
}
void dfs(int idx)
{
	if(vis == 1) return ;
	if(idx >= n - m) 
	{
		check();
		return ;
	}
	p[idx] = 1;
	dfs(idx + 1);
	p[idx] = 2;
	dfs(idx + 1);
	return ;
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> T;
	while(T --)
	{
		cin >> n >> m;
		for(int i = 0;i < n;i ++)
			cin >> a[i];
		for(int i = 0;i < m;i ++)
			cin >> b[i];
		if(c == 3)
		{
			int res = 0;
			for(int i = 0;i < n;i ++)
				res = res ^ a[i];
			if(res == b[0])
			{
				puts("Yes");
				for(int i = 1;i <= n - m;i ++) cout << 1 << " ";
				cout << endl;
			}
			else puts("No");
			continue;
		}
		if(c <= 2)
		{
			vis = 0;
			dfs(0);
			if(vis == 0)
				puts("No");
		}
	}
	return 0;
}
