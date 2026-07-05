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
int c,t,n,k;
bool s[505],a[505],txB = 1;
void readc()
{
	char ch = getchar();
	int len = 0;
	while (ch != '0' && ch != '1') ch = getchar();
	while (ch == '0' || ch == '1')
	{
		s[++len] = ch - '0';
		if (s[len] == 1) txB = 0;
		ch = getchar();
	}
}
int calc(int m)
{
	int res = 0;
	for (int i=1;i<=m;i++)
	{
		bool tag = 0;
		for (int j=i;j<=m;j++)
		{
			if (s[j-i+1] > a[j]) tag = 1;
			if (s[j-i+1] < a[j] && tag == 0) break;
			if (tag || j-i+1 < n) res++;
		}
	}
	return res;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c = read();
	t = read();
	while (t--)
	{
		n = read();
		k = read();
		readc();
		if (txB && (n > 20 || k > 500))
		{
			if (k < (n-1)*n/2-1 || n == 1)
			{
				puts("Impossible");
				continue;
			}
			int lst = 0, p = 0;
			while (p < k)
			{
				lst++;
				if (p + min(lst,n-1) > k)
				{
					putchar('1');
					lst = 0;
				}
				else putchar('0');
				p += min(lst,n-1);
			}
			puts("");
			continue;
		}
		bool flag = 0;
		for (int i=n+1;i<=15;i++)
		{
			if (flag) break;
			for (int j=0;j<(1<<i);j++)
			{
				for (int p=0;p<i;p++) 
				{
					if (j & (1<<p)) a[p+1] = 1;
					else a[p+1] = 0;
				}
				if (calc(i) == k)
				{
					flag = 1;
					for (int p=1;p<=i;p++)
					{
						putchar(a[p]+'0');
					}
					puts("");
					break;
				}
			}
		}
		if (flag == 0) puts("Impossible");
	}
	return 0; 
} 
