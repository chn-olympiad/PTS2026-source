#include<iostream>
using namespace std;

void sub1()
{
	int n = 0, kk = 0;
	string str;
	cin >> n >> kk;
	cin >> str;
	for ( int p = n; p <= 15; p ++ )
	{
		for ( int i = 0; i <= ( 1 << p ) - 1; i ++ )
		{
			int tot = 0, flag = 0;
			for ( int j = 1; j <= p; j ++ )
			{
				bool f = 0;
				int sam = 0;
				for ( int k = j; k <= p; k ++ )
				{
					int now = ( i >> ( p - k ) ) & 1;
					if ( k - j < n && str[k-j] - '0' == now ) sam ++;
					if ( f == 0 && now > str[k-j] - '0' ) break;
					if ( now < str[k-j] - '0' ) f = 1;
					tot ++;
//					cout << now << "?" << j << "qwq" << k << " " << sam << endl;
				}
				flag += ( sam == n );
			}
//			cout << p << " " << i << " " << tot << " " << flag << endl;
			if ( flag != 0 && tot - flag == kk )
			{
				for ( int k = p-1; k >= 0; k -- ) cout << ( ( i >> k ) & 1 );
				cout << "\n";
				return;
			}
		}
	}
	cout << "Impossible\n";
}
void sub2()
{
	
}
void solve( int c, int t )
{
	sub1();
//	else if ( c <= 6 ) sub2();
}
int main()
{
	freopen( "string.in", "r", stdin );
	freopen( "string.out", "w", stdout );
	int c, t;
	cin >> c >> t;
	while( t -- ) solve( c, t );
	return 0;
}