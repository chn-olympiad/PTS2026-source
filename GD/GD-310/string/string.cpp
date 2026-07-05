#include <bits/stdc++.h>
using namespace std;
const int N = 220;
int t, n, m;
char s[N], ss[N];
int check(int len)
{
	int cnt = 0;
	for(int i = 1; i <= len; i++)
	{
		int j = 1;
		while(j <= n && i+j-1 <= len)
		{
			if(s[j] != ss[i+j-1])
				break;
			j++;
		}
		if(j > n)
			cnt += n-1;
		else if(i+j-1 > len)
			cnt += j-1;
		else if(ss[i+j-1] < s[j])
			cnt += len-i+1;
		else if(ss[i+j-1] > s[j])
			cnt += j-1;
	}
	if(cnt > m)
		return 0;
	if(cnt == m)
		return 1;
	return 2;
}
bool js(int len)
{
	int S = 1<<len;
	for(int i = 0; i < S; i++)
	{
		for(int j = 0; j <= len; j++)
		{
			if(j != 0)
				ss[j] = '0'+(i&(1<<j-1)? 1:0);
			for(int k = 1; k <= n; k++)
				ss[j+k] = s[k];
			if(j == 0)
				for(int k = j+1; k <= len; k++)
					ss[n+k] = '0'+(i&(1<<k-1)? 1:0);
			if(check(len+n) == 1)
			{
				printf("%s\n", ss+1);
				return true;
			}
		}
	}
	return false;
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &t, &t);
	while(t--)
	{
		for(int i = 1; i <= 200; i++)
			s[i] = ss[i] = NULL;
		scanf("%d%d%s", &n, &m, s+1);
		for(int i = 1; i <= n; i++)
			ss[i] = s[i];
		if(check(n) == 0)
		{
			printf("Impossible\n");
			continue;
		}
		bool p = false;
		for(int i = 1; i <= 10; i++)
			if(js(i))
			{
				p = true;
				break;
			}
		if(p == false)
			printf("Impossible\n");
	}
	return 0;
}
