#include<bits/stdc++.h>
using namespace std;
const int K = 3010, M = 6010, N = 210;
bitset<K>b[M][N][2];
struct nx
{
	int k, b, nx;
}p[N][2];
int n, k;
char s[N];
int nxt[N];
void slove()
{
	scanf("%d%d%s", &n, &k, s + 1);
	if(s[1] == '0')
	{
		p[0][0] = (nx){0, (n > 1), 1};
		p[0][1] = (nx){0, 0, 0};
	}
	if(s[1] == '1')
	{
		p[0][0] = (nx){1, 0, 0};
		p[0][1] = (nx){0, (n > 1), 1};
	}
	for(int i = 1; i <= n; i++)
	{
		int now = nxt[i - 1];
		while(now && s[now + 1] != s[i])now = nxt[now];
		if(i != 1 && s[now + 1] == s[i])now++;
		nxt[i] = now;
		for(int j = 0; j < 2; j++)
		{
			p[i][j] = (nx){0, 0, 0};
			int now = i;
			if(now == n)now = nxt[now];
			while(true)
			{
				if(s[now + 1] - '0' == j)
				{
					p[i][j].nx = max(p[i][j].nx, now + 1);
					if(now + 1 != n)p[i][j].b++;
				}
				if(s[now + 1] == '1' && !j)
					p[i][j].k++;
				if(!now)break;
				now = nxt[now];
			}
		}
	}
	for(int i = 0; i <= n; i++)
	{
		b[0][i][0].reset();
		b[0][i][1].reset();
	       	b[0][i][i == n][k] = 1;
	}
	for(int i = 1; i < M; i++)
	{
		for(int j = 0; j <= n; j++)
		for(int f = 0; f <= 1; f++)
		{
			b[i][j][f].reset();
			for(int t = 0; t < 2; t++)
			{
				b[i][j][f] |= (b[i - 1][p[j][t].nx][f] >> (p[j][t].k * i + p[j][t].b));
				if(f && j == n)
					b[i][j][f] |= (b[i - 1][p[j][t].nx][0] >> (p[j][t].k * i + p[j][t].b));
			}
		}
		if(b[i][0][1][0])
		{
			int now = i, pp = 0, r = 1, sk = 0;
			while(now)
			{
				for(int t = 0; t < 2; t++)
				{
					int w = sk + (p[pp][t].k * now + p[pp][t].b);
					if(w < K && b[now - 1][p[pp][t].nx][r][w])
					{
						printf("%c", char('0' + t));
						sk = w;
						pp = p[pp][t].nx;
						break;
					}
					if(w < K && pp == n && b[now - 1][p[pp][t].nx][0][w])
					{
						printf("%c", char('0' + t));
						sk = w;
						pp = p[pp][t].nx;
						r = 0;
						break;
					}
				}
				now--;
			}
			printf("\n");
			return;
		}
	}
	printf("Impossible\n");
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, t;
	scanf("%d%d", &c, &t);
	while(t--)slove();
	return 0;
}
