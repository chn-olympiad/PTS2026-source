#include <iostream>
#include <vector>
#include <map>
#include <queue>

#define ll long long
#define maxn 507
#define M 998244353

using namespace std;

ll T , n ,m , C , vis[101][101] , a[maxn] , b[maxn] , c[maxn] , f[maxn][maxn];

ll dfs( ll x, ll y )
{
    if( x < 0 || y < 0 ) return 0;
    if( vis[x][y] ) return vis[x][y] - 1;
    if( x == 0 && y == 1 ) return 1;
   // cout <<x <<" " << y << "\n";
   vis[x][y] = 1 + ( dfs( x +1  , y - 2 ) | dfs( x - 2 , y + 1 ) );
    return vis[x][y] - 1;
}

int main()
{
    freopen( "night.in" ,"r" , stdin );
    freopen( "night.out" , "w" , stdout );
  // cout <<dfs( 4 , 0 );
   // for( int i = 1 ; i<= 100 ; ++i )
    //    if( i % 2 == 0 && dfs( 0 , i ) )
    //        cout <<i <<" ";
   // return 0;
    ll tmp = 0 , cnt = 0;
    for( int i = 0 ; i <= 100 ; ++i )
        for( int j = 0 ; j <= 100 ; ++j )
            tmp = dfs( i , j );
    cin >> C >> T;
    while( T -- ) {
        cin >>n >>m;
        for( int i =1  ; i <= n ; ++i ) cin >> a[i];
        for( int i = 1 ; i <= m ; ++i ) cin >> b[i];
        if( n <= 16 ) {
                ll w = 0;
            for( int i = 0 ; i < ( 1 <<( n - m ) ) ; ++i ) {
                for( int i = n + 1 ; i <= 2 * n ; ++i ) {
                    c[i] = a[i - n];
                }
                ll l = n + 1 , r = 2 * n;
                for( int j = 0 ; j < n - m ; ++j )
                    if( !( i &( 1 << j ) ) ) {
                        l += 2; c[++r] = ( c[l - 1] ^ ( c[l - 2] ) );
                    }else {
                        r -= 2; c[--l] = ( c[r + 1] ^ c[r + 2] );
                    }
                ll o = 0;
                for( int k =1  ; k <= m ; ++k ) if( c[k+ l - 1] != b[k] ) o = 1;
              //  for( int k = 0 ; k <  )
                if( !o ) {
                    cout << "Yes\n";
                   //cout <<i <<"\n";
                for( int j = 0 ; j < ( n - m ) ; ++j )
                    if( i & ( 1 <<j ) ) cout << 2 <<" ";
                else cout <<1 <<" ";
                cout << "\n";
                w = 1;
                    break;
                }
            }
            if( w == 0 ) cout <<"No\n";
        }else if( m == 1 ) {
            ll sum =0 ;
            for( int i = 1 ; i <= n ; ++i ) sum ^= a[i];
            if( sum == b[1] ) {
                cout <<"Yes\n";
                for( int i = 1 ; i < n ; ++i ) cout << 1 <<" ";
                cout << "\n";
            }else cout << "No\n";
        }else {
            for( int i = 4; i <= n ; ++i ) {
                a[i - 3] = a[i]; b[i - 3] = b[i];
            }
            n -= 3; m -= 3; f[0][0] = 1;
            for( int i = 1 ;i <= n ; ++i ) a[i] ^= a[i - 1];
            ll pos = 0;
            for( int i = 1 ; i <= n ; ++i )
            if( a[i] != b[i] ) {
                pos = i - 1; break;
            }
            for( int i = 1;  i<= pos ; ++i ) f[i][i] = 1;
            ll o = 0;
            for( int x = 0 ; x <= pos ; ++x ) {
                f[x][m] = 1;
                for( int i = x + 1 ; i <= n ; ++i )
                for( int j = 1 ; j <= m ; ++j ) {
                    f[i][j] = 0;
                    for( int k = 0 ; k < i ; ++k )
                        if( ( ( i - k ) % 6 == 4 ) && ( a[i] ^ a[k] ) == b[j] ) {
                            f[i][j] |= f[k][j + 1];
                          //  cout << k <<" " << i <<" " << j <<"\n";
                        }
                }
                if( x <= m ) o |= f[n][m - x];
            }
            if( o ) {
                cout << "Yes\n";
                for( int i = 1 ;i  <= n - m ; ++i ) cout << 1 <<" ";
                cout << "\n";
            }else cout << "No\n";
        }
    }
    return 0;
}
