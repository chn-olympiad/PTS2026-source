#include<bits/stdc++.h>
using namespace std ;
#define qvq return 0

const long long N = 1e6 + 10, mod = 998244353 ;

int n, k, sn, stn ;

string str, s, ans ;

bool dfs( int st, bool f, int cnt )
{
	if( ( ans.size() && st >= ans.size() ) || st > 7 )	return false ;
	
	bool flag = false ;
	
	if( stn % ( 1 << n ) == sn )	f = true ;
	
	for(int i=1; i<=st; i++)	if( ( ( stn % ( 1 << i ) ) >> max( 0, ( i - n ) ) ) < sn )	cnt++ ;
	
	if( cnt > k )	return false ;
	
	if( f )
	{
		if( cnt == k )
		{
			ans = str ;
			return true ;
		}
	}
	
	stn <<= 1 ;
	str.push_back( '0' ) ;
	flag |= dfs( st + 1, f, cnt ) ;
	str[st] = '1' ;
	stn++ ;
	flag |= dfs( st + 1, f, cnt ) ;
	str.pop_back() ;
	stn >>= 1 ;
	
	return flag ;
}

signed main()
{
//	freopen( "string1.in", "r", stdin ) ;
//	freopen( "test.out", "w", stdout ) ;
	
	ios_base::sync_with_stdio( false ) ;
	cin.tie( nullptr ), cout.tie( nullptr ) ;
	
	int id, qwq ;	cin >> id >> qwq ;
	
	if( id <= 3 )
	{
		while( qwq-- )
		{
			ans = "" ;	sn = 0 ;
			
			cin >> n >> k >> s ;
			
			for(int i=1; i<=n; i++)	sn = ( sn << 1 ) + s[i-1] - '0' ;
			
			if( !dfs( 0, false, 0 ) )	cout << "Impossible" << endl ;
			else					cout << ans << endl ;
		}
	}
	else if( id <= 6 )
	{
		while( qwq-- )
		{
			cin >> n >> k >> str ;
			if( k != 0 )	cout << "Impossible" << endl ;
			else			cout << str << endl ;
		}
	}
	else if( id <= 9 )
	{
		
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