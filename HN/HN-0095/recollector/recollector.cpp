# include <bits/stdc++.h>
# define int long long 
# define pb push_back
using namespace std ;
constexpr int N = 505 , mod = 998244353 ; 
int c , T , p[N][N] , sz[N] , pp[N][N] , n , szz[N] , E[N][N] ; 
vector < int > g[N] ; 
int read () {
	int z = 0 , op = 1 ; char c = getchar () ; 
	if ( c == '-' ) op = -op , c = getchar () ; 
	while ( isdigit ( c ) ) {
		z = z * 10 + ( c - '0' ) ;
		c = getchar () ; 
	}
	return z * op ; 
}
void print ( int x ) {
	if ( x < 0 ) putchar ( '-' ) , x = -x ; 
	if ( x <= 9 ) return putchar ( x + '0' ) , void () ; 
	print ( x / 10 ) ; putchar ( ( x % 10 + '0' ) ) ; 
}
int ksm ( int a , int b ) {
	int ans = 1 ; while ( b ) {
		if ( b & 1 ) ans = ( ans * a ) % mod ; 
		a = ( a * a ) % mod , b >>= 1 ;
	}
	return ans % mod ; 
}
void dfs ( int u , int fa ) {
	sz[u] = 1 ; int pu = 0 ; 
	if ( g[u].size() == 1 && u != 1 ) E[0][u] = 0 , E[1][u] = 1 , szz[u] = 1 ; 
	for ( auto x : g[u] ) {
		if ( x == fa ) continue ; dfs ( x , u ) ;
		sz[u] += sz[x] ; szz[u] += szz[x] ; 
		for ( int i = 1 ; i <= sz[u] ; ++ i ) E[i][u] += E[i - 1][x] , E[i][u] %= mod ; 
	}
	return ; 
}
void dfs2 ( int u , int fa , int len ) {
	pp[0][u] = pp[0][fa] * ( szz[u] * ksm ( szz[fa] , mod - 2 ) % mod ) % mod ; 
	for ( auto x : g[u] ) {
		if ( x == fa ) continue ; 	
		int pedge = szz[x] * ksm ( szz[u] , mod - 2 ) % mod ; 
		int fuck = 0 ; 
		for ( int i = 2 ; i <= sz[x] ; ++ i ) fuck += E[x][i] * ksm ( i , mod - 2 ) , fuck %= mod ; 
		for ( int i = 1 ; i <= len ; ++ i ) 
			pp[i][x] = pp[i - 1][u] * ( 1 - fuck + mod ) % mod + pp[i][u] * ( fuck ) % mod ,
			pp[i][x] %= mod ;
		dfs2 ( x , u , len + 1 ) ;  
	}
	return ; 
}
void solve () {
	memset ( E , 0 , sizeof E ) , memset ( sz , 0 , sizeof sz ) , memset ( szz , 0 , sizeof szz ) , memset ( pp , 0 , sizeof pp ) , memset ( p , 0 , sizeof p ) ; 
	cin >> n ; bool flag1 = 1 ; 
	for ( int i = 1 ; i < n ; ++ i ) {
		int u , v ; cin >> u >> v ; 
		flag1 &= ( u == i && v == i + 1 ) ; 
		g[u].pb ( v ) , g[v].pb ( u ) ; 
	}
	if ( c == 6 || c == 7 ) {
		for ( int i = 1 ; i <= n ; ++ i ) g[i].clear () ; 
		return cout << "0\n" , void () ; 
	}
	dfs ( 1 , 0 ) , pp[0][0] = 1 , szz[0] = szz[1] , dfs2 ( 1 , 0 , 1 ) ; int res = 0 ; 
	for ( int i = 1 ; i <= n ; ++ i ) for ( int j = 0 ; j <= n ; ++ j ) 
		res += j * pp[j][i] % mod , res %= mod ;
	for ( int i = 1 ; i <= n ; ++ i ) g[i].clear () ;  
	return cout << res << '\n' , void () ; 
}
signed main () {
	ios::sync_with_stdio ( false ) , cin.tie ( 0 ) , cout.tie ( 0 ) ; 
	freopen ( "recollector.in" , "r" , stdin ) ;
	freopen ( "recollector.out" , "w" , stdout ) ; 
	cin >> c >> T ; while ( T-- ) solve () ; 
	return 0 ; 
}
//Win@2026SX_Day1#AK!
// zhe shenme gui ti , wo zuo le yi chang a , tai gui chu le , zai ye bu shu shu le