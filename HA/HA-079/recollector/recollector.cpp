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
const int N = 5005;
const int M = 10005;
const int mod = 998244353;
int t,n,c,u,v,cnt=1,head[N],ans;
int ver[M],nxt[M],f[N],res1,res2;
int dp[N][N],inv[N*N],dep[N];
bool vis[M];
void add(int x,int y)
{
	ver[++cnt] = y;
	nxt[cnt] = head[x];
	head[x] = cnt;
}
void dfs(int u,int fa)
{
	f[u] = 1;
	dep[u] = dep[fa] + 1;
	for (int i=head[u];i;i=nxt[i])
	{
		int v = ver[i];
		if (v == fa) continue;
		dfs(v,u);
		f[u] = max(f[u],f[v]+1);
	}
}
void solve(int u,int fa)
{
	for (int i=head[u];i;i=nxt[i])
	{
		int v = ver[i];
		if (v == fa) continue;
		dp[v][0] = dp[u][0];
		for (int j=0;j<=dep[u];j++)
		{
			dp[v][j+1] = (dp[u][j+1] + dp[u][j]) % mod;
		}
		for (int j=0;j<=dep[v];j++)
		{
			ans = (1ll * ans + 1ll * dp[v][j] * j % mod) % mod;
		}
		solve(v,u);
	}
}
int qpow(int x,int y)
{
	int res = 1;
	while (y)
	{
		if (y & 1) res = 1ll * res * x % mod;
		x = 1ll * x * x % mod;
		y >>= 1;
	}
	return res;
}
void init()
{
	inv[0] = 1;
	for (int i=1;i<=5000;i++)
	{
		inv[i] = qpow(i,mod-2);
	}
	return;
}
void calc(int u,int fa)
{
	int tot = 0, gl = 1;
	f[u] = 1;
	for (int i=head[u];i;i=nxt[i])
	{
		int v = ver[i];
		if (v == fa) continue;
		calc(v,u);
		if (vis[i]) f[u] = f[v] + 1;
	}
	for (int i=head[u];i;i=nxt[i])
	{
		int v = ver[i];
		if (v == fa) continue;
		tot += f[v];
		if (vis[i]) gl = f[v];
	}
	res1 = 1ll * res1 * gl % mod;
	res1 = 1ll * res1 * inv[tot] % mod;
}
void calc2(int u,int fa,int len)
{
	res2 += len;
	for (int i=head[u];i;i=nxt[i])
	{
		int v = ver[i];
		if (v == fa) continue;
		if (vis[i]) calc2(v,u,len);
		else calc2(v,u,len+1);
	}
}
void solve2(int u)
{
	if (u == n+1)
	{
		res1 = 1;
		res2 = 0;
		calc(1,0);
		calc2(1,0,0);
		ans = (1ll * res1 * res2 % mod + 1ll * ans) % mod;
		return;
	}
	bool flag = 1;
	for (int i=head[u];i;i=nxt[i])
	{
		int v = ver[i];
		if (dep[v] < dep[u]) continue;
		flag = 0;
		vis[i] = 1;
		vis[i^1] = 1;
		solve2(u+1);
		vis[i] = 0;
		vis[i^1] = 0;
	}
	if (flag) solve2(u+1);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c = read();
	t = read();
	init();
	while (t--)
	{
		cnt = 1;
		ans = 0;
		for (int i=1;i<=n;i++) 
		{
			head[i] = 0;
			for (int j=0;j<=n;j++)
			{
				dp[i][j] = 0;
			}
		}
		n = read(); 
		for (int i=1;i<n;i++)
		{
			u = read();
			v = read();
			add(u,v);
			add(v,u);
		}
		dfs(1,0);
		if (n <= 20)
		{
			solve2(1);
			write(ans);
			puts("");
			continue;
		}
		write(ans);
		puts("");
	}
	return 0; 
} 
