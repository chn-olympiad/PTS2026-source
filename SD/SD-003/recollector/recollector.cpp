#include <bits/stdc++.h>
using namespace std;
const int N = 5e3+10, P = 998244353;
#define int long long
typedef long long LL;
int n, c, t;
vector<int> g[N];
int l[N], l2[N][N], ans;
int cnt[N];
LL qsm(int a, int k)
{
	LL res = 1;
	while(k)
	{
		if(k&1) res = res*a%P;
		a = a*a%P;
		k /= 2;
	}
	return res;
}
LL rd()
{
	int x=0, f=1; char c=getchar();
	while(c<'0'||c>'9') f-=2*(c=='-'), c=getchar();
	while(c>='0'&&c<='9') x=x*10+c-'0', c=getchar();
	return x*f;
}
void wrt(int x)
{
	if(x<0) putchar('-'), x=-x;
	if(x>9) wrt(x/10);
	putchar('0'+x%10);
}
void dfs(int u, int fa)
{
	cnt[u] = 1;
	int ll = 0;
	for(int v : g[u])
	{
		if(v == fa) continue;
		dfs(v, u);
		cnt[u] += cnt[v];
		ll = (ll+l[v])%P;
	}
	if(cnt[u]==1)
	{
		l[u]=1, l2[u][1]=l2[u][0]=1;
		return;
	}
	l[u] = 1;
	for(int v : g[u])
	{
		if(v == fa) continue;
		int p = 0;
		for(int i = 1; i <= n; i++)
		{
			p += ((l2[v][i]*i)%P*qsm(ll-l[v]+i+P,P-2))%P;
			p %= P;
		}
//		int p = (l2[v][0]*(ll-l[v]+P)%P+1)%P;
//		p = qsm(p, P-2);
		ans = (ans+(1-p+P)*cnt[v]%P)%P;
		l[u] = (l[u]+p*l[v]%P)%P;
		for(int i = 2; i <= n; i++) l2[u][i] = (l2[u][i]+(p*l2[v][i-1]%P))%P;
	}
	for(int i = 2; i <= n; i++) l2[u][0] = (l2[u][0]+l2[u][i]*qsm(i, P-2))%P;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=rd(), t=rd();
	while(t--)
	{
		n = rd();
		for(int i = 1; i <= n; i++) g[i].clear();
		memset(l, 0, sizeof(l));
		memset(l2, 0, sizeof(l2));
		ans = 0;
		for(int i = 1; i < n; i++)
		{
			int u=rd(), v=rd();
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1, 0);
		cout << ans << endl;
	}
	return 0;
}

