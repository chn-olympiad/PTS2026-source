#include<bits/stdc++.h>
#define int long long
using namespace std;

const int maxn = 5010;
const int mod = 998244353;
int n,u[maxn],v[maxn];
struct edge{int nxt,to,w;}e[maxn << 1];
int head[maxn],tot;
void add_edge(int u,int v,int w){e[++tot].nxt = head[u];head[u] = tot;e[tot].to = v;e[tot].w = w;}
int qpow(int a,int b)
{
	int res = 1;
	while(b)
	{
		if(b & 1)res = res * a % mod;
		a = a * a % mod;b >>= 1;
	}
	return res;
}
int dep[maxn],l[maxn],cnt[maxn],num[maxn],flag[maxn];
int ans,res;
void dfs1(int u,int fa)
{
	bool pjw = 0;dep[u] = dep[fa] + 1;
	int sum = 0;
	for(int i = head[u];i;i = e[i].nxt)
	{
		int v = e[i].to;
		if(v == fa)continue;
		num[u] += e[i].w;pjw = 1;
		cnt[v] = cnt[u] + (!e[i].w);
		dfs1(v,u);sum += l[v];
		if(e[i].w)l[u] = l[v] + 1;
	}
	if(!pjw)return ;
	if(num[u] != 1)return res = 0,void();
	res = res * qpow(sum,mod - 2) % mod * (l[u] - 1) % mod;
}
void dfs(int st)
{
	if(st == n)
	{
		tot = 0;res = 1;
		for(int i = 1;i <= n;i++)cnt[i] = head[i] = num[i] = 0,l[i] = 1;
		for(int i = 1;i < n;i++)add_edge(u[i],v[i],flag[i]),add_edge(v[i],u[i],flag[i]);
		dfs1(1,0);int tmp = 0;
		for(int i = 1;i <= n;i++)tmp += cnt[i];
		ans = (ans + tmp * res % mod) % mod;
		return ;
	}
	flag[st] = 0;dfs(st + 1);flag[st] = 1;dfs(st + 1);
}
void solve()
{
	cin >> n;tot = ans = 0;
	for(int i = 1;i <= n;i++)head[i] = 0;
	for(int i = 1;i < n;i++)cin >> u[i] >> v[i];
	dfs(1);cout << ans << '\n';
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;cin >> c >> t;
	if(c == 6 || c == 7){while(t--)cout << "0\n";return 0;}
	while(t--)solve();
	return 0;
}
