#include <cstdio>
#include <iostream>
using namespace std;
const int N = 2e2 + 5;
int c, t, n, k, a[N];
char s[N];

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	scanf("%d%d", &c, &t);
	while(t--)
	{
		scanf("%d%d", &n, &k), scanf("%s", s + 1);
		for(int i = 1;i <= n;i++)a[i] = s[i] ^ 48;
		if(c <= 3)
		{
			
		}
		else if(c <= 6)
		{
			int cnt = ((1 + n) * n >> 1) - 1;
			if(k < cnt)puts("Impossible");
			else
			{
				int x = (k - cnt) / (n - 1);
				for(int i = 1;i <= n + x;i++)putchar('0');
				x = (k - cnt) % (n - 1);
				for(int i = n - 1;i >= 1;i--)
					if((i * (i + 1) >> 1) <= x)
					{
						x -= (i * (i + 1) >> 1), putchar('1');
						for(int j = 1;j <= i;j++)putchar('0');
					}
				while(x)putchar('1'), putchar('0'), x--;
				puts("");
			}
		}
	}
	return 0;
}
