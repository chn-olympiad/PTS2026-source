# include <bits/stdc++.h>
# define pub push_back
# define puf push_front
# define pob pop_back
# define pof pop_front
using namespace std ; 
constexpr int N = 256 ; 
int c , T , a[N] , b[N] , n , m , sum[N] , f[N][N] ; 
void solve () {
	memset ( f , 0 , sizeof f ) , memset ( sum , 0 , sizeof sum ) ;
	int xora = 0 , xorb = 0 ; 
	cin >> n >> m ; 
	for ( int i = 1 ; i <= n ; ++ i ) cin >> a[i] , xora ^= a[i] ; 
	for ( int i = 1 ; i <= m ; ++ i ) cin >> b[i] , xorb ^= b[i] ; 
	if ( xora != xorb ) return cout << "No\n" , void () ; 
	if ( c <= 2 ) {
		for ( int s = 0 ; s < ( 1 << ( n - m ) ) ; ++ s ) {
			deque < int > dq ; 
			for ( int i = 1 ; i <= n ; ++ i ) dq.pub ( a[i] ) ; 
			for ( int j = n - m - 1 ; ~ j ; -- j ) {
				if ( s >> j & 1 ^ 1 ) {
					int x = dq.front () ; dq.pof () ; 
					int y = dq.front () ; dq.pof () ; 
					dq.pub ( x ^ y ) ; 
				}
				else {
					int x = dq.back () ; dq.pob () ; 
					int y = dq.back () ; dq.pob () ; 
					dq.puf ( x ^ y ) ; 
				}
			}
			bool flag = 1 ; 
			for ( int i = 1 ; i <= m ; ++ i ) {
				int x = dq.front () ; dq.pof () ;
				if ( x != b[i] ) { flag = 0 ; break ; }
			}
			if ( flag ) {
				cout << "Yes\n" ; 
				for ( int j = n - m - 1 ; ~ j ; -- j ) 
					cout << ( s >> j & 1 ) + 1 << " " ; 
				cout << '\n' ; return ; 
			}
		}
		cout << "No\n" ; 
		return ; 
	}
	if ( c == 3 ) {
		if ( xora == xorb ) {
			cout << "Yes\n" ; 
			for ( int i = 1 ; i < n ; ++ i ) cout << 1 << " " ; 
			cout << '\n' ; return ; 
		}
		else return cout << "No\n" , void () ; 
	}
	if ( c <= 6 ) {
		int xorn = 0 ; 
		for ( int i = 1 ; i <= n ; ++ i ) {
			xorn ^= a[i] ;
			if ( xorn == b[2] && xora ^ xorn == b[1] ) 
				return cout << "Yes\n" , void () ; 
		}
		return cout << "No\n" , void () ;
	}
	f[0][0] = 1 ; 
	for ( int i = 1 ; i <= n ; ++ i ) sum[i] = sum[i - 1] ^ a[i] ; 
	for ( int i = 1 ; i <= n ; ++ i ) {
		for ( int j = 1 ; j <= m ; ++ j ) {
			for ( int k = 0 ; k < i ; ++ k )
				f[i][j] |= ( f[k][j - 1] && sum[i] ^ sum[k] == b[j] ) ; 
		}
	}
	if ( f[n][m] ) return cout << "Yes\n" , void () ; 
	else return cout << "No\n" , void () ; 
}
signed main () {
	ios::sync_with_stdio ( false ) , cin.tie ( 0 ) , cout.tie ( 0 ) ; 
	freopen ( "night.in" , "r" , stdin ) ;
	freopen ( "night.out" , "w" , stdout ) ; 
	cin >> c >> T ; 
	while ( T-- ) solve () ; 
}