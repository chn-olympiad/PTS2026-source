#include <bits/stdc++.h>
using namespace std;
#define rint register int 
const int N = 750 + 5;
int n , m , c , t;
int a[ N ] , b[ N ];
namespace sub1
{
  int c[ N ] , d[ N ];
  bool vis;
  bool check ( int l , int r )
  {
    // cerr << r - l + 1 << ' ' << c[ l ] << '\n';
    for ( rint i = 1 ; i <= m ; i ++ )
      if ( b[ i ] != c[ l + i - 1 ] ) 
        return 0;
    return 1;
  }
  void dfs ( int l , int r )
  {
    if ( r - l + 1 == m )
    {
      if ( check ( l , r ) ) 
      {
        cout << "Yes\n";
        for ( rint i = 1 ; i <= n - m ; i ++ )
          cout << d[ i ] << ' ';
        cout << '\n';
        vis = 1;
        return;
      }
      return;
    }
    // for ( rint i = l ; i <= r ; i ++ ) cerr << c[ i ] << ' '; cerr << '\n';
    int x = c[ l ] , y = c[ l + 1 ];
    c[ r + 1 ] = c[ l ] ^ c[ l + 1 ];
    d[ n - ( r - l ) ] = 1;
    // for ( rint i = l + 2 ; i <= r + 1 ; i ++ ) cerr << c[ i ] << ' '; cerr << '\n'; cerr << '\n';
    dfs ( l + 2 , r + 1 );
    c[ l ] = x , c[ l + 1 ] = y;
    if ( vis ) return;
    x = c[ r ] , y = c[ r - 1 ];
    c[ l - 1 ] = c[ r ] ^ c[ r - 1 ];
    d[ n - ( r - l ) ] = 2;
    dfs ( l - 1 , r - 2 );
    c[ r ] = x , c[ r - 1 ] = y;
  }
  void main ()
  {
    vis = 0;
    for ( rint i = 1 ; i <= n ; i ++ ) c[ i + 250 ] = a[ i ];
    dfs ( 251 , 250 + n );
    if ( ! vis ) cout << "No\n";
  }
}
namespace sub2
{
  void main ()
  {
    int ans = 0;
    for ( rint i = 1 ; i <= n ; i ++ ) ans ^= a[ i ];
    if ( ans != b[ 1 ] ) return cout << "No\n" , void ();
    cout << "Yes\n";
    for ( rint i = 1 ; i < n ; i ++ )
      cout << "1 ";
    cout << '\n';
  }
}
signed main ()
{
  freopen ( "night.in" , "r" , stdin );
  freopen ( "night.out" , "w" , stdout );
  ios :: sync_with_stdio ( 0 ); cin. tie ( 0 ) , cout. tie ( 0 );
  cin >> c >> t;
  while ( t -- )
  {
    cin >> n >> m;
    for ( rint i = 1 ; i <= n ; i ++ )
      cin >> a[ i ];
    for ( rint i = 1 ; i <= m ; i ++ )
      cin >> b[ i ];
    if ( n - m <= 16 ) sub1 :: main ();
    else if ( m == 1 ) sub2 :: main ();
    else cout << "No\n";
  }
  return 0;
}