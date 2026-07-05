#include<bits/stdc++.h>
using namespace std;
const int N = 100010;
int c, T;
int n, m, k;
string str;
int t[N], s[N];
int sum, delta;
double cnt;
int sumt[N];
int vis, res[N];
void generate()
{
	for(int i = 1;i <= N;i ++)
		sumt[i] = sumt[i - 1] + i;
}
void check(int x)
{
	int d = 0;
	for(int i = 1;i <= x - n + 1;i ++)
		if(res[i] == s[0])
		{
			int f = 1;
			for(int j = 0;j < n;j ++)
				if(res[j + i] != s[j])
				{
					f = 0;
					break;
				}
			if(f == 1) d = 1;
		}
	if(d == 0) return ;
	int tot = 0;

	for(int l = 1;l <= x;l ++)
		for(int r = l;r <= x;r ++)
		{
			int f = 0;
			for(int i = 0;i < n;i ++)
			{
				if(res[i + l] < s[i] || i + l > r)
				{
					f = 1;
					break;
				}
				if(res[i + l] > s[i]) break;
			}
			if(f) 
			{
				tot ++;
			}
		}
	if(tot == k)
	{
		vis = 1;
		for(int i = 1;i <= x;i ++) cout << res[i];
		cout << endl;
	}
	return ;
}
void dfs(int idx, int x)
{
	if(vis == 1) return ;
	if(idx > x)
	{
		 check(x);
		 return ;
	}
	res[idx] = 0;
	dfs(idx + 1, x);
	res[idx] = 1;
	dfs(idx + 1, x);
	return ;
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	generate();
	while(T --)
	{
		cin >> n >> k;
		cin >> str;
		bool flag = 0;
		for(int i = 0;i < n;i ++)
		{
			s[i] = str[i] - '0';
			if(s[i] == 1) flag = 1;
		}
		if(c <= 3 && c >= 1)
		{
			vis = 0;
			for(int i = n;i <= 15 && vis == 0;i ++) dfs(1, i);
			if(vis == 0)
				puts("Impossible");
			continue;
		}
		sum = n * (n + 1) / 2 - 1;
		delta = k - sum;
		if(delta < 0) 
		{
			puts("Impossible");
			continue;
		}
		if(delta == 0)
		{
			cout << str << endl;
			continue;
		}
		if(!flag)
		{
			if(delta / (n - 1) * (n - 1) == delta)
			{
				for(int i = 1;i <= delta / (n - 1);i ++) cout << 0;
				cout << str << endl;
				continue;
			}
			else
			{
				int t1 = delta / (n - 1);
				delta = delta - delta / (n - 1) * (n - 1);
				int minx = 2000, p = 0;
				for(int i = 0;i <= 5;i ++)
				{
					int res = 0;
					int tmp = delta + i * (n - 1);
					for(int j = n - 1;j >= 1 && tmp > 0;j --)
						res = res + tmp / sumt[j] * (j + 1), tmp -= tmp / sumt[j] * sumt[j];
					if(tmp == 0 && minx > res - i) minx = min(minx, res - i), p = i;
				}
				for(int i = 1;i <= t1 - p;i ++) cout << 0;
				cout << str;
				delta += p * (n - 1);
				for(int j = n - 1;j >= 1;j --)
					if(delta / sumt[j])
					{
						for(int i = 1;i <= delta / sumt[j];i ++)
						{
							cout << 1;
							for(int u = 1;u <= j;u ++)
								cout << 0;
						}
						delta -= delta / sumt[j] * sumt[j];
					}
				cout << endl;
				continue;
			}
		}
		cnt = (sqrt((2 * n + 1) * (2 * n + 1) + 8 * delta) - 2 * n - 1) / 2.0;
		int cntt = cnt;
		if(cnt == cntt && flag)
		{
			for(int i = 1;i <= cnt;i ++) cout << 0;
			cout << str << endl;
			continue;
		}
	}
	return 0;
}
