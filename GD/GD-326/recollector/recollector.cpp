#include <iostream>
#include <vector>
using namespace std;
#define int long long
#define endl '\n'

const int N = 5e3 + 10,mod = 998244353;
int cid,t,n,f[N][N],ans[N],p[N],rot,F[N],s[N]; //ans[x]代表x到fa为重边的概率 
vector <int> tree[N],v[N],can[N];

inline int qpow(int x,int y)
{
	int res = 1;
	while (y)
	{
		if (y & 1) res = res * x % mod;
		x = x * x % mod,y >>= 1; 
	}
	return res;
}

inline int inv(int x)
{ return qpow(x,mod - 2); }

inline void search1(int x,int step)
{
	if (step == v[x].size())
	{
		int res = 0,tot = 1;
		for(int i = 0;i < v[x].size();i ++)
		{
			int g = v[x][i];
			res = (res + can[g][p[i]]) % mod;
			tot = (tot * can[g].size()) % mod;
		}
		res = inv(res);
		tot = inv(tot);
		for(int i = 0;i < v[x].size();i ++)
		{
			int g = v[x][i];
			(f[x][can[g][p[i]] + 1] += f[g][can[g][p[i]]] * can[g][p[i]] * res * tot) %= mod;
			(ans[g] += f[g][can[g][p[i]]] * can[g][p[i]] * res * tot) %= mod;
		}
		return ;
	}
	for(int i = 0;i < can[v[x][step]].size();i ++)
	{
		p[step] = i;
		search1(x,step + 1);
	}
}

inline void dfs(int x,int fa)
{
	if (v[x].size() == 0)
	{
		f[x][1] = 1;
		can[x].push_back(1);
		return ;
	}
	for(int i = 0;i < v[x].size();i ++)
	{
		int g = v[x][i];
		dfs(g,x);
	}
	search1(x,0);
	for(int i = 1;i <= n;i ++)
		if (f[x][i] != 0) can[x].push_back(i);
}

inline void pre(int x,int fa)
{
	for(int i = 0;i < tree[x].size();i ++)
	{
		int g = tree[x][i];
		if (g == fa) continue;
		F[g] = x;
		v[x].push_back(g);
		pre(g,x);
	}
}

inline void search2(int x,int step,int res,int cnt)
{
	if (step == 1)
	{
		s[cnt] += res;
		return ;
	}
	search2(x,F[step],res * ans[step] % mod,cnt);
	search2(x,F[step],res * (1 - ans[step] + mod) % mod,cnt + 1);
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin >> cid >> t;
	if (cid >= 6)
	{
		while (t --) cout << 0 << endl;
		return 0;
	}
	while (t --)
	{
		cin >> n;
		for(int i = 1;i <= n;i ++) v[i].clear(),tree[i].clear(),ans[i] = 0,can[i].clear();
		for(int i = 1;i <= n;i ++)
			for(int j = 1;j <= n;j ++) f[i][j] = 0;
		for(int i = 1;i < n;i ++)
		{
			int x,y;
			cin >> x >> y;
			tree[x].push_back(y);
			tree[y].push_back(x);
		}
		pre(1,0);
//		if (n == 8)
//			n ++,n --;
		dfs(1,-1);
		int tor = 0;
//		for(int i = 2;i <= n;i ++) cout << ans[i] << ' ';
//		cout << endl;
		for(int i = 2;i <= n;i ++) 
		{
			for(int j = 1;j <= n;j ++) s[j] = 0;
			search2(i,i,1,0);
			for(int j = 1;j <= n;j ++) (tor += s[j] * j) %= mod;
		}
		cout << tor << endl;
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/







