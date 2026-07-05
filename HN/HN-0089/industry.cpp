#include <bits/stdc++.h>
#define ull unsigned long long
#define rint register int
using namespace std;
const int N = 2000 + 5;
int c , n , d[ N ] , s[ N ] , f[ N ][ N ] , z[ N ][ N ] , tot[ N ] , fa[ N ];
ull hsh[ N ][ N ]; 
vector < int > e[ N ] , g[ N ];
void dfs ( int x , int fa )
{
  :: fa[ x ] = fa;
  for ( auto y : e[ x ] ) if ( y ^ fa )
  {
    d[ x ] ++ , s[ x ] ++ , g[ x ]. push_back ( y );
    dfs ( y , x );  
  }
}
int id[ N ];
bool cmp ( int i , int j )
{
  int l = 0 , r = min ( s[ i ] , s[ j ] ) , ans , mid;
  // if ( i == 20 && j == 23 ) cerr << ans 
  while ( l <= r )
  {
    mid = l + r >> 1;
    if ( hsh[ i ][ mid ] == hsh[ j ][ mid ] ) l = mid + 1 , ans = mid;
    else r = mid - 1;
  }
  if ( ans == min ( s[ i ] , s[ j ] ) ) return s[ i ] < s[ j ];
  return z[ i ][ ans + 1 ] > z[ j ][ ans + 1 ];
}
bool check ( int i , int j )
{
  int l = 0 , r = min ( s[ i ] , s[ j ] ) , ans , mid;
  while ( l <= r )
  {
    mid = l + r >> 1;
    if ( hsh[ i ][ mid ] == hsh[ j ][ mid ] ) l = mid + 1 , ans = mid;
    else r = mid - 1;
  }
  if ( ans == min ( s[ i ] , s[ j ] ) ) return s[ i ] == s[ j ];
  return 0;
}
queue < int > q;
signed main ()
{
  freopen ( "industry.in" , "r" , stdin );
  freopen ( "industry.out" , "w" , stdout );
  ios :: sync_with_stdio ( 0 );
  cin. tie ( 0 ) , cout. tie ( 0 );
  cin >> c >> n;
  for ( rint i = 1 ; i <= n ; i ++ )
    hsh[ i ][ 0 ] = 1;
  for ( rint i = 1 ; i < n ; i ++ )
  {
    int u , v; cin >> u >> v; 
    e[ u ]. push_back ( v ) , e[ v ]. push_back ( u );
  }
  for ( rint i = 1 ; i <= n ; i ++ )
  {
    for ( rint j = 1 ; j <= n ; j ++ )
      d[ j ] = s[ j ] = 0 , g[ j ]. clear () , tot[ j ] = 0;
    dfs ( i , 0 );
    // for ( rint  i = 1 ; i <= n ; i ++ )
    //   cerr << fa[ i ] << ' ' << d[ i ] << '\n';
    // cerr << '\n';
    int l = 1 , r = 0;
    int p = n;
    for ( rint i = 1 ; i <= n ; i ++ )
      if ( ! d[ i ] )
        q. push ( i );
    while ( r < n )
    {
      // cerr << l << ' ' << r << '\n';
      l = r + 1;
      // if ( i == 13 ) cerr << d[ 1 ] << '\n';
      while ( q. size () ) 
      {
        id[ ++ r ] = q. front () , q. pop ();
        // if ( i == 13 ) cerr << id[ r ] << ' ';
      }
      sort ( id + l , id + r + 1 , cmp );
      p -= ( r - l );
      // if ( i == 13 ) cerr << id[ r ] << ' ' << "\n----------------\n";// << cmp ( 17 , 7 ) << '\n';
      // if ( i == 13 ) cerr << cmp ( 20 , 23 ) << '\n';
      int u = p;
      // cerr << p << '\n';
      f[ i ][ id[ r ] ] = p;
      for ( rint j = r - 1 ; j >= l ; j -- )
      {
        // cerr << id[ j ] << ' ';
        f[ i ][ id[ j ] ] = ++ p;
        if ( check ( id[ j ] , id[ j + 1 ] ) ) f[ i ][ id[ j ] ] = f[ i ][ id[ j + 1 ] ];
        // f[ i ][ id[ j ] ] = p;
      }
      // cerr << '\n';
      p = u - 1;
      // for ( rint j = r ; j >= l ; j -- )
      // {
      //   ++ tot[ fa[ id[ j ] ] ];
      //   hsh[ fa[ id[ j ] ] ][ tot[ fa[ id[ j ] ] ] ] = hsh[ fa[ id[ j ] ] ][ tot[ fa[ id[ j ] ] ] - 1 ] * 1301 + f[ i ][ id[ j ] ];
      //   z[ fa[ id[ j ] ] ][ tot[ fa[ id[ j ] ] ] ] = f[ i ][ id[ j ] ];
      // }
      for ( rint j = l ; j <= r ; j ++ )
      {
        d[ id[ j ] ] = -1;
        if ( -- d[ fa[ id[ j ] ] ] == 0 ) 
        {
          // if ( i == 13 ) cerr << fa[ id[ j ] ] << '\n';
          q. push ( fa[ id[ j ] ] );
          sort ( g[ fa[ id[ j ] ] ]. begin () , g[ fa[ id[ j ] ] ]. end () , [ & ] ( int x , int y ) { return f[ i ][ x ] < f[ i ][ y ]; } );
          for ( rint k = 1 ; k <= g[ fa[ id[ j ] ] ]. size () ; k ++ )
          {
            int y = g[ fa[ id[ j ] ] ][ k - 1 ];
            // if ( fa[ id[ j ] ] == 23 && i == 13 ) cerr << y << '\n';
            hsh[ fa[ id[ j ] ] ][ k ] = hsh[ fa[ id[ j ] ] ][ k - 1 ] * 1301 + f[ i ][ y ];
            z[ fa[ id[ j ] ] ][ k ] = f[ i ][ y ];
          }
        } 
      }
      // for ( rint i = 1 ; i <= n ; i ++ )
      //   cerr << d[ i ] << ' ';
      // cerr << '\n';
      // break;
    }
    // cerr << p << '\n';
    for ( rint j = 1 ; j <= n ; j ++ )
      f[ i ][ j ] -= p;
  }
  // cerr << f[ 13 ][ 20 ] << '\n';
  // cerr << f[ 18 ][ 16 ] << '\n';
  // for ( rint i = 1 ; i <= n ; i ++ , cerr << '\n' )
  //   for ( rint j = 1 ; j <= n ; j ++ )
  //     cerr << f[ i ][ j ] << ' ';
  int m; cin >> m;
  while ( m -- )
  {
    int s , t , ox , oy , r; cin >> s >> t >> ox >> oy >> r;
    cout << ( f[ s ][ t ] <= r ) << '\n';
  }
  return 0;
}