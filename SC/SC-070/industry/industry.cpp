#include<iostream>
#include<algorithm>
#include<vector>
#include<random>
using namespace std;


#define N 100005

int n;
vector <int> g[N*2];

namespace sub2
{
	int siz[N], dep[N], son[N], fat[N], top[N];
	void dfs1( int x, int f, int d )
	{
		dep[x] = d, fat[x] = f, siz[x] = 1;
		for ( auto u : g[x] )
		{
			if ( u == f ) continue;
			dfs1( u, x, d+1 );
			siz[x] += siz[u];
			if ( !son[x] || siz[u] > siz[son[x]] ) son[x] = u;
		}
	}
	void dfs2( int x, int tp )
	{
		top[x] = tp;
		if ( !son[x] ) return;
		dfs2( son[x], tp );
		for ( auto u : g[x] )
		{
			if ( u == son[x] || u == fat[x] ) continue;
			dfs2( u, u );
		}
	}
	int get_len( int x, int y )
	{
		int ret = 0;
		while( top[x] != top[y] )
		{
			if ( dep[top[x]] < dep[top[y]] ) swap( x, y );
			ret += dep[x] - dep[top[x]] + 1;
			x = fat[top[x]];
		}
		if ( dep[x] < dep[y] ) swap( x, y );
		ret += dep[x] - dep[y] + 1;
		return ret;
	}
	void solve()
	{
		int q = 0;
		cin >> q;
		dfs1( 1, 0, 1 );
		dfs2( 1, 1 );
		while( q -- )
		{
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if ( ox + oy == 2 ) cout << get_len( s, t ) << endl;
			else if ( ox + oy == 0 )
			{
				if ( s == t ) cout << "1\n";
				else cout << "0\n";
			}
			else cout << 1 << "\n";
		}
	}
}
namespace sub3
{
	int dep[N], maxx[N];
	void dfs( int x, int f, int d )
	{
		dep[x] = maxx[x] = d;
		for ( auto u : g[x] )
		{
			if ( u == f ) continue;
			dfs( u, x, d+1 );
			maxx[x] = max( maxx[x], dep[u] );
		}
	}
	bool cmp( int s1, int s2 )
	{
		return maxx[s1] > maxx[s2];
	}
	int comp( int x, int y, int f1, int f2 )
	{
		if ( maxx[x] == maxx[y] )
		{
//			cout << "QAQ!!!" << x << " " << y << endl;
			sort( g[x].begin(), g[x].end(), cmp );
			sort( g[y].begin(), g[y].end(), cmp );
			auto i = g[x].begin(), j = g[y].begin();
			for ( ; i != g[x].end() && j != g[y].end(); i ++, j ++ )
			{
				if ( (*i) == f1 || (*j) == f2 ) continue;
				int res = comp( *i, *j, x, y );
				if ( res != 2 ) return res;
			}
			return g[x].size() == g[y].size() ? 2 : g[x].size() < g[y].size();
		}
		return maxx[x] < maxx[y];
	}
	bool check( int x, int y )
	{
		bool flag = 0;
		for ( auto u : g[x] ) flag |= ( u == y );
		if ( !flag ) return 0;
		int maxs = 0;
		dfs( 1, 0, 1 );
		for ( auto u : g[x] )
		{
			if ( !maxs ) maxs = u;
			int ret = comp( maxs, u, x, x );
			if ( ret == 1 ) maxs = u;
			if ( ret == 2 && u == y ) maxs = u;
		}
		if ( maxs == y ) return 1;
		return 0;
	}
	void solve()
	{
		int q = 0;
		cin >> q;
		while( q -- )
		{
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if ( check( s, t ) ) cout << "1\n";
			else cout << "0\n";
		}
	}
}
namespace sub1
{
	void solve()
	{
		int x = 0;
		for ( int i = 1; i <= n; i ++ )
		{
			if ( g[i].size() == n - 1 ) 
			{
				x = i;
				break;
			}
		}
		int q = 0;
		cin >> q;
		while( q -- )
		{
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if ( s != x && t != x )
			{
				if ( ox == 0 && oy == 0 )
				{
					if ( r >= 3 ) cout << "1\n";
					else cout << "0\n";
				}
				if ( ox == 1 && oy == 0 )
				{
					if ( r >= 3 ) cout << "3\n";
					else cout << r << "\n";
				}
				if ( ox == 0 && oy == 1 )
				{
					if ( r >= 3 ) cout << "3\n";
					else cout << r << "\n";
				}
				if ( ox + oy == 2 )
				{
					if ( r >= 3 ) cout << "9\n";
					if ( r == 2 ) cout << "7\n";
					if ( r == 1 ) cout << "3\n";
				}
			}
			else if ( s == x && t == x ) cout << "1\n";
			else if ( s == x || t == x )
			{
				if ( ox + oy == 0 )
				{
					if ( r >= 2 ) cout << "1\n";
					else cout << "0\n";
				}
				if ( ox + oy == 1 )
				{
					if ( r >= 2 ) cout << "2\n";
					else cout << "1\n";
				}
				if ( ox + oy == 2 )
				{
					if ( r >= 2 ) cout << "4\n";
					else cout << "2\n";
				}
			}
		
		}
	}
}
void solve()
{
	int c;
	cin >> c >> n;
	for ( int i = 1; i < n; i ++ )
	{
		int u, v;
		cin >> u >> v;
		g[u].push_back( v ), g[v].push_back( u );
	}
	if ( c == 1 ) sub1::solve();
	else if ( c == 2 ) sub2::solve(); 
	else if ( c == 3 || c == 4 ) sub3::solve();
}
signed main() 
{
	freopen( "industry.in", "r", stdin );
	freopen( "industry.out", "w", stdout );
	solve();
	return 0;
}