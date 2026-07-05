#include<iostream>
#include<vector>
using namespace std;

#define N 5005
#define mod 998244353
#define int long long

int n;
vector<int> g[N*2];

int ksm( int a, int x )
{
	int k = a, res = a; x --;
	for ( ; x; x >>= 1, k = k * k % mod )
	{
		if ( x & 1 ) res = res * k % mod;
	}
	return res;
}
namespace sub1
{
	int pss[N][N], siz[N], ans = 0;
	pair <int, int> pre[N];
	vector <int> chs[N], bro;
	void dfs2( int p, int s, int rt, int now )
	{
		if ( now == bro.size() + 1 )
		{
//			if ( rt == 1 ) cout << rt << " " << p << " " << s << endl;
			for ( int i = 1; i < now; i ++ ) 
			{
				int rec = ksm( s, mod - 2 ) % mod;
				int ls = pre[i].first % mod * rec % mod;
				int rs = ( rec * s % mod - ls + mod ) % mod;
//				cout << pre[i].first << "/" << s << " " << siz[pre[i].second] << " " << pre[i].second << endl;
				if ( pss[rt][pre[i].first+1] == 0 ) chs[rt].push_back( pre[i].first + 1 );
				pss[rt][pre[i].first+1] += ls * p % mod, ans += p * siz[pre[i].second] % mod * rs % mod, ans %= mod;
				pss[rt][pre[i].first+1] %= mod;
			}
			return;
		}
		int x = bro[now-1];
		for ( auto i : chs[x] )
		{
			pre[now] = make_pair( i, x );
			dfs2( p * pss[x][i] % mod, s + i, rt, now + 1 );
		}
	}
	void dfs( int x, int f )
	{
		siz[x] = 1;
		for ( auto u : g[x] )
		{
			if ( u == f ) continue;
			dfs( u, x ), siz[x] += siz[u];
		}
//		cout << "arr:" << x << endl;
		bro.clear();
		for ( auto u : g[x] )
		{
			if ( u == f ) continue;
			bro.push_back( u );
		}
//		cout << "\n";
		if ( siz[x] == 1 ) pss[x][1] = 1, chs[x].push_back( 1 );
		else dfs2( 1, 0, x, 1 );
	}
};
void solve( int c, int t )
{
	cin >> n;
	for ( int i = 1; i < n; i ++ )
	{
		int u, v;
		cin >> u >> v;
		g[u].push_back( v ), g[v].push_back( u );
	}
	sub1::dfs( 1, 0 );
	cout << sub1::ans << endl;
	sub1::ans = 0;
	for ( int i = 1; i <= n; i ++ )
	{
		g[i].clear(), sub1::chs[i].clear();
		for ( int j = 1; j <= n; j ++ ) sub1::pss[i][j] = 0;
	}
}
signed main()
{
	freopen( "recollector.in", "r", stdin );
	freopen( "recollector.out", "w", stdout );
	ios::sync_with_stdio( false );
	cin.tie( 0 ), cout.tie( 0 );
	int c, t;
	cin >> c >> t;
	while( t -- ) solve( c, t );
	return 0;
}