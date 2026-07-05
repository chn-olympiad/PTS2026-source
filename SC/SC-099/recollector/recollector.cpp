#include<bits/stdc++.h>
using namespace std ;
#define qvq return 0

const long long N = 1e6 + 10, mod = 998244353 ;

long long n, len[N], siz[N], ans ;

vector<long long> e[N] ;

long long clx( long long x ) { return ( x % mod + mod ) % mod ; }

long long qpow( long long a, long long b )
{
	long long ret = 1 ;
	while( b )
	{
		if( b & 1 )	ret = ret * a % mod ;
		a = a * a % mod ;	b >>= 1 ;
	}
	return ret ;
}

long long inv( long long x ) { return qpow( x, mod - 2 ) ; }

void dfs( long long st, long long fa )
{
	siz[st] = 1 ;	len[st] = 1 ;
	long long sl = 0 ;
	for( auto x : e[st] )
	{
		if( x == fa )	continue ;
		dfs( x, st ) ;
		siz[st] += siz[x] ;
		sl = clx( sl + len[x] ) ;
	}
	len[st] = clx( sl * inv( e[st].size() - ( st != 1 ) ) + 1 ) ;
	for( auto x : e[st] )
	{
		if( x == fa )	continue ;
		int p = clx( inv( sl ) * ( sl - len[x] ) ) ;
		ans = clx( ans + p * siz[x] ) ;
	}
}

signed main()
{
//	freopen( "recollector2.in", "r", stdin ) ;
//	freopen( "recollector.out", "w", stdout ) ;
	
	ios_base::sync_with_stdio( false ) ;
	cin.tie( nullptr ), cout.tie( nullptr ) ;
	
	int id, qwq ;	cin >> id >> qwq ;
	
	while( qwq-- )
	{
		ans = 0 ;
		
		cin >> n ;
		
		for(int i=1; i<=n; i++)	e[i] = {} ;
		
		for(int i=1; i<n; i++)
		{
			int u, v ;	cin >> u >> v ;
			e[u].push_back( v ) ;
			e[v].push_back( u ) ;
		}
		
		dfs( 1, 0 ) ;
		
		cout << ans << endl ;
	}
	
	qvq ;
}
//oldmoon:)
//	  |    |---|
//	--|--  |   |
//	  |    |---|
//	|---|  |   |
//	|   |  |---|
//	|---| /    |