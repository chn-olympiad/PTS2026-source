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
		res = (res << 3) + (res << 1) + ch - '0';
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
	putchar(x%10+'0');
}
const int N = 100005;
const int M = 200005;
int n,m,u,v,head[N];
unsigned long long val[2005];
int nxt[M],ver[M],cnt,c,f[2005][2005];
int s,t,op1,op2,r;
void add(int x,int y)
{
	ver[++cnt] = y;
	nxt[cnt] = head[x];
	head[x] = cnt;
}
void dfs(int u,int fa)
{
	for (int i=head[u];i;i=nxt[i])
	{
		int v = ver[i];
		if (v == fa) continue;
		dfs(v,u);
		val[u] += val[v] * (n+1);
	}
	if (val[u] == 0) val[u] = 1;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c = read();
	n = read();
	for (int i=1;i<n;i++)
	{
		u = read();
		v = read();
		add(u,v);
		add(v,u);
	}
	m = read();
	for (int i=1;i<=n;i++) 
	{
		for (int j=1;j<=n;j++) val[j] = 0;
		dfs(i,0);
		for (int j=1;j<=n;j++)
		{
			f[i][j] = 1;
			for (int k=1;k<=n;k++)
			{
				f[i][j] += (val[k] > val[j]);
			}
		}
	}
	while (m--)
	{
		s = read();
		t = read();
		op1 = read();
		op2 = read();
		r = read();
		write(f[s][t] <= r);
		puts("");
	}
	return 0;
} 
