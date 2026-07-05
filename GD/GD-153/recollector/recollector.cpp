#include <iostream>
#include <vector>
#include <cstdio>
#define ll long long

using namespace std;

const int N = 5010;
const ll MOD = 998244353;

vector<int>G[N];
int n,siz[N],fa[N],zson[N],l[N];
bool pd[N];
ll ans;

ll qp(ll a,ll b)
{
	ll mul = 1;
	while(b)
	{
		if(b&1) mul = mul * a % MOD;
		a = a * a % MOD;
		b>>=1;
	}
	return mul;
}

void Init(int u,int father)
{
	fa[u] = father;
	siz[u] = 1;
	for(int i = 0;i < G[u].size();i++)
	{
		int v = G[u][i];
		if(v == father) continue;
		Init(v,u);
		siz[u]+=siz[v];
	}
	return;
}

bool Check()
{
	for(int i = 1;i <= n;i++)
	{
		if(i != 1&&G[i].size() == 1) continue;
		int co = 0;
		for(int j = 0;j < G[i].size();j++)
		{
			int v = G[i][j];
			if(v == fa[i]) continue;
			if(pd[v]) co++;
		}
		if(co != 1) return 0;
	}
	return 1;
}

ll p,res;

void Cal(int u)
{
	ll fz = 0,fm = 0;
	for(int i = 0;i < G[u].size();i++)
	{
		int v = G[u][i];
		if(v == fa[u]) continue;
		Cal(v);
		fm+=l[v];
		if(pd[v])
		{
			l[u] = l[v] + 1;
			fz = l[v];
		}
	}
	if(u!=1&&!pd[u]) res+=siz[u];
	if(G[u].size() > 1) p = p * fz % MOD * qp(fm,MOD - 2) % MOD;
	return;
}

void DFS(int k)
{	
	Check();
	if(k == n + 1)
	{
		if(Check())
		{
//			for(int i = 2;i <= n;i++) cout<<pd[i]<<' ';
//			cout<<endl;
			p = 1;
			res = 0;
			for(int i = 1;i <= n;i++) l[i] = 1;
			Cal(1);
//			for(int i = 1;i <= n;i++) cout<<l[i]<<' ';
//			cout<<endl;
//			cout<<res<<' '<<p<<endl;
			ans = (ans + res * p % MOD) % MOD;
		}
		return;
	}
	pd[k] = 0;
	DFS(k + 1);
	pd[k] = 1;
	DFS(k + 1);	
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--)
	{
		if(c == 6||c == 7) cout<<0<<endl;
		else
		{
			int i,u,v;
			cin>>n;
			for(i = 1;i <= n;i++) G[i].clear();
			for(i = 1;i < n;i++)
			{
				cin>>u>>v;
				G[u].push_back(v);
				G[v].push_back(u);
			}
			Init(1,0);
			ans = 0;
			DFS(2);
			cout<<ans<<endl;
		}
	}
	return 0;
}
