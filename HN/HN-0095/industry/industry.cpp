# include <bits/stdc++.h>
# define pb push_back
using namespace std ;
constexpr int N = 1e5 + 5 ;  
int c , n , m , fa[N][24] , dep[N] ; 
vector < int > g[N] ;
void pd ( int u , int ff ) {
	fa[u][10] = ff , dep[u] = dep[ff] + 1 ; 
	for ( int i = 1 ; i < 24 ; ++ i ) 
		fa[u][i] = fa[fa[u][i - 1]][i - 1] ; 
	for ( auto x : g[u] ) if ( x != ff ) pd ( x , u ) ; 
}
int LCA ( int u , int v ) {
	if ( dep[u] < dep[v] ) swap ( u , v ) ; 
	for ( int j = 23 ; ~ j ; -- j ) 
		if ( ( dep[u] - dep[v] ) >> j & 1 ) u = fa[u][j] ; 
	if ( u == v ) return u ; 
	for ( int j = 23 ; ~ j ; -- j ) 
		if ( fa[u][j] != fa[v][j] ) u = fa[u][j] , v = fa[v][j] ; 
	return fa[u][0] ; 
}
int getdis ( int u , int v ) { return dep[u] + dep[v] - 2 * dep[LCA (u , v)] ; }
signed main () {
	freopen ( "industry.in" , "r" , stdin ) ; 
	freopen ( "industry.out" , "w" , stdout ) ; 
	cin >> c >> n ; 
	for ( int i = 1 ; i < n ; ++ i ) {
		int u , v ; cin >> u >> v ; 
		g[u].pb ( v ) , g[v].pb ( u ) ; 
	}
	cin >> m ; 
	if ( c == 1 ) {
		int root = 0 ; 
		for ( int i = 1 ; i <= n ; ++ i ) if ( g[i].size() == n - 1 ) 
		{ root = i ; break ; }
		while ( m -- ) {
			int s , t , ox , oy , r ; 
			cin >> s >> t >> ox >> oy >> r ; 
			if ( s == t ) {
				cout << "1\n" ;
				continue ; 
			}
			if ( s != root && t != root ) {
				if ( ox == 0 && oy == 0 ) cout << ( r > 2 ) << "\n" ;
				else if ( ox + oy == 2 ) cout << 3 + 4 * ( r >= 2 ) + 2 * ( r >= 3 ) << "\n" ; 
				else cout << min ( 3 , r ) << "\n" ; 
				continue ; 
			}
			if ( ( s == root ) + ( t == root ) == 1 ) {
				if ( s != root ) swap ( s , t ) , swap ( ox , oy ) ; 
				if ( ox == 0 && oy == 0 ) cout << ( r >= 2 ) << "\n" ;
				else if ( ox + oy == 2 ) cout << 2 + 2 * ( r >= 2 ) << "\n" ; 
				else cout << min ( 2 , r ) << "\n" ; 
			}
		}
		return 0 ; 
	}
	pd ( 1 , 0 ) ; 
	while ( m-- ) {
		int s , t , ox , oy , r ; 
		cin >> s >> t >> ox >> oy >> r ; 
		if ( ox == 0 && oy == 0 ) {
			int res = 0 ; 
			for ( int i = 1 ; i <= n ; ++ i )  
				res += ( getdis ( t , i ) <= getdis ( s , t ) ) ; 
			cout << ( res <= r ) << "\n" ; 
		}
	}
	return 0 ;
}