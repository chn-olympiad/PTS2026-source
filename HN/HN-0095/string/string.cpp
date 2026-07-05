# include <bits/stdc++.h>
# define pb push_back
using namespace std ;
constexpr int N = 300 ; 
int c , T , n , k ; 
string S ; 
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
void solve () {
	cin >> n >> k >> S , S = ' ' + S ; 
	if ( c <= 3 ) {
		for ( int len = 1 ; len <= 15 ; ++ len ) {
			for ( int s = 0 ; s < ( 1 << len ) ; ++ s ) {
				string now = "" ; 
				for ( int j = len - 1 ; ~ j ; -- j ) now.pb ( char ( ( s >> j & 1 ) + '0' ) ) ; 
				string ans = now ; 
				now = ' ' + now ; 
				int cnt = 0 , flag = 0 ; 
				for ( int l = 1 ; l <= len ; ++ l ) {
					string bd = " " ;
					for ( int r = l ; r <= len ; ++ r ) {
						bd.pb ( now[r] ) ;  
						if ( bd < S ) ++ cnt ; 
						if ( bd == S ) flag = 1 ; 
					}
				}
				if ( cnt == k && flag ) return cout << ans << '\n' , void () ; 
			}
		}
		return cout << "Impossible\n" , void () ; 
	}
	else if ( c <= 6 ) {
		int rest = k - ( 1 + n ) * n / 2 + 1 ; 
		if ( rest >= 0 ) {
			for ( int p = 0 ; rest / ( n - 1 ) - p >= n ; ++ p ) {
				int mod = rest % ( n - 1 ) + p * ( n - 1 ) ; 
				string ans = "" ; 
				for ( int i = 1 ; i <= n + rest / ( n - 1 ) - p ; ++ i ) ans.pb ( '0' ) ; 
				for ( int i = n - 1 ; i >= 1 ; -- i ) {
					if ( mod - ( 1 + i ) * i / 2 >= 0 ) {
						ans.pb ( '1' ) ; 
						for ( int j = 1 ; j <= i ; ++ j ) ans.pb ( '0' ) ; 
						mod -= ( 1 + i ) * i / 2 ; 
					}
				}
				if ( mod == 0 ) return cout << ans << '\n' , void () ; 
			}
			return cout << "Impossible\n" , void () ; 
		}
		else return cout << "Impossible\n" , void () ; 
	}
}
signed main () {
	ios::sync_with_stdio ( false ) , cin.tie ( 0 ) , cout.tie ( 0 ) ; 
	freopen ( "string.in" , "r" , stdin ) ;
	freopen ( "string.out" , "w" , stdout ) ; 
	cin >> c >> T ; while ( T-- ) solve () ; 
	return 0 ; 
}