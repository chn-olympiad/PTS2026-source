#include <bits/stdc++.h>
using namespace std;
int read()
{
	int res = 0;
	char ch = getchar();
	bool tag = 0;
	while ((ch < '0' || ch > '9') && ch != '-') ch = getchar();
	if (ch == '-')
	{
		tag = 1;
		ch = getchar();
	}
	while (ch >= '0' && ch <= '9')
	{
		res = (res << 1) + (res << 3) + ch - '0';
		ch = getchar();
	}
	if (tag) res = -res;
	return res;
}
void write(int x)
{
	if (x < 0)
	{
		putchar('-');
		x = -x;
	}
	if (x >= 10) write(x/10);
	putchar('0'+x%10);
}
int c,t,n,m,a[255],b[255];
deque<int> s;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c = read();
	t = read();
	while (t--)
	{
		n = read();
		m = read();
		for (int i=1;i<=n;i++)
		{
			a[i] = read();
		}
		for (int i=1;i<=m;i++)
		{
			b[i] = read();
		}
		if (m == 1)
		{
			int res = 0;
			for (int i=1;i<=n;i++)
			{
				res = res ^ a[i];
			}
			if (res == b[1])
			{
				puts("Yes");
				for (int i=1;i<=n-m;i++)
				{
					putchar('1');
					putchar(' ');
				}
				puts("");
			}
			else puts("No");
			continue;
		}
		bool flag = 1;
		if (m == n)
		{
			for (int i=1;i<=n;i++)
			{
				if (a[i] != b[i])
				{
					flag = 0;
					break;
				}
			}
			if (flag) 
			{
				puts("Yes");
				puts("");
			}
			else puts("No");
			continue; 
		}
		for (int i=0;i<(1<<(n-m));i++)
		{
			bool tag = 1;
			for (int j=1;j<=n;j++)
			{
				s.push_back(a[j]);
			}
			for (int j=0;j<(n-m);j++)
			{
				if (i & (1<<j)) 
				{
					int s1 = s.front();
					s.pop_front();
					int s2 = s.front();
					s.pop_front();
					s.push_back(s1^s2);
				}
				else
				{
					int s1 = s.back();
					s.pop_back();
					int s2 = s.back();
					s.pop_back();
					s.push_front(s1^s2);
				}
			}
			for (int j=1;j<=m;j++)
			{
				int s1 = s.front();
				s.pop_front();
				if (s1 != b[j])
				{
					tag = 0;
				}
			}
			if (tag)
			{
				puts("Yes");
				flag = 0;
				for (int j=0;j<n-m;j++)
				{
					if (i & (1<<j)) putchar('1');
					else putchar('2');
					putchar(' ');
				}
				puts("");
				break;
			}
		}
		if (flag) puts("No");
	}
	return 0; 
} 
