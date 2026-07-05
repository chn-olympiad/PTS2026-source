#include <bits/stdc++.h>
using namespace std;
const int N = 300;
int t, n, m, a[N], b[N], c[N*3];
unordered_map<int, int> mm;
bool js(int len)
{
	int S = 1<<len;
	for(int i = 0; i < S; i++)
	{
		int l = n, r = n-1;
		for(int j = 1; j <= n; j++)
			c[++r] = a[j];
		for(int j = 0; j < len; j++)
			if(i&(1<<j))
			{
				c[++r] = c[l]^c[l+1];
				l += 2;
			}
			else
			{
				c[--l] = c[r]^c[r-1];
				r -= 2;
			}
		bool p = true;
		for(int j = 1; j <= m; j++)
			if(c[l+j-1] != b[j])
			{
				p = false;
				break;
			}
		if(p)
		{
			printf("Yes\n");
			for(int j = 0; j < len; j++)
				if(i&(1<<j))
					printf("1 ");
				else
					printf("2 ");
			printf("\n");
			return true;
		}
	}
	return false;
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &t, &t);
	while(t--)
	{
		scanf("%d%d", &n, &m);
		int xr1 = 0, xr2 = 0;
		for(int i = 1; i <= n; i++)
		{
			scanf("%d", &a[i]);
			xr1 ^= a[i];
		}
		for(int i = 1; i <= m; i++)
		{
			scanf("%d", &b[i]);
			xr2 ^= b[i];
		}
		if(xr1 != xr2)
		{
			printf("No\n");
			continue;
		}
		int cnt = 0;
		mm.clear();
		for(int i = 1; i <= n; i++)
			mm[a[i]]++;
		for(int i = 1; i <= m; i++)
			if(mm[a[i]] != 0)
			{
				cnt++;
				mm[a[i]]--;
			}
		if(cnt < 2*m-n)
		{
			printf("No\n");
			continue;
		}
		if(n-m <= 20)
		{
			if(js(n-m) == false)
				printf("No\n");
			continue;
		}
		printf("Yes\n");
		for(int i = 1; i <= n-m; i++)
			printf("1 ");
		printf("\n");
	}
	return 0;
}
