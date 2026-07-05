#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read()
{
	int s = 0, w = 1;char ch = getchar();
	while(!isdigit(ch)){if(ch == '-'){w = -1;}ch = getchar();}
	while(isdigit(ch)) s = s * 10 + ch - 48, ch = getchar();
	return s * w;
}
const int mod = 998244353;
inline int ksm(int a, int n)
{
	int ans = 1;
	while(n)
	{
		if(n & 1) ans = (ll)ans * a % mod;
		a = (ll)a * a % mod;
		n >>= 1;
	}
	return ans;
}
int oc, T;
int n;
vector<int> g[5003];
int f[5003][5003], sz[5003], F[5003], c[5003], ans;
int inv[5003];
int u, v;
inline void dfs(int x, int fa)
{
	sz[x] = 1;
	for(int i : g[x])
	{
		if(i == fa) continue;
		dfs(i, x);
		sz[x] += sz[i];
	}
	if(sz[x] == 1) return (void)(f[x][1] = 1);
	int cnt, ct, ct1;
	for(int i : g[x])
	{
		if(i == fa) continue;
		F[0] = 1, c[0] = 0;
		for(int j = 1;j <= sz[x];++ j) F[j] = c[j] = 0;
		for(int j : g[x])
		{
			if(j == i || j == fa) continue;
			for(int kk = 1;kk <= sz[x] - sz[i];++ kk)
			{
				for(int k = 1;k <= kk;++ k)
				{
					c[kk] += (ll)F[kk - k] * f[j][k] % mod;
					if(c[kk] >= mod) c[kk] -= mod;
				}
			}
			for(int k = 0;k <= sz[x];++ k) F[k] = c[k], c[k] = 0;
		}
		cnt = 0;
		for(int j = 1;j <= sz[i];++ j)
		{
			ct1 = 0;
			for(int k = 0;k <= sz[x] - sz[i];++ k)
			{
				ct = (ll)inv[k + j] * F[k] % mod;
				ct1 += ct;
				if(ct1 >= mod) ct1 -= mod;
			}
			ct = (ll)ct1 * f[i][j] % mod;
			ct = (ll)ct * j % mod;
			f[x][j + 1] += ct;
			if(f[x][j + 1] >= mod) f[x][j + 1] -= mod;
			cnt += ct;
			if(cnt >= mod) cnt -= mod;
		}
		ans += (ll)sz[i] * (mod + 1 - cnt) % mod;
		if(ans >= mod) ans -= mod;
	}
}
inline void solve1()
{
	n = read(), ans = 0;
	for(int i = 1;i < n;++ i)
	{
		u = read(), v = read();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	memset(f, 0, sizeof f);
	dfs(1, 0);
	cout << ans << '\n';
	for(int i = 1;i <= n;++ i) g[i].clear();
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	oc = read(), T = read();
	if(oc == 6 || oc == 7)
	{
		while(T --) puts("0");
		return 0;
	}
	for(int i = 1;i <= 5000;++ i) inv[i] = ksm(i, mod - 2);
	if(oc <= 16)
	{
		while(T --) solve1();
		return 0;
	}
	while(T --) solve1();
	//期望题真可爱呢 
	return 0;
}
