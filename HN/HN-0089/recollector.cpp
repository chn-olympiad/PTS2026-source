#include <bits/stdc++.h>
using namespace std;
#define rint register int 
const int N = 5000 + 5 , mod = 998244353;
int c , t , n;
vector < int > e[ N ];
int f[ N ][ N ] , inv[ N ] , mx[ N ] , sz[ N ] , sum[ N ] , g[ N ][ N ] , h[ N ][ N ] , id[ N ] , lim[ N ] , s[ N ];
int ans;
// int x , y , mx;
// int dis[ N ];
// void getx ( int x , int fa )
// {

// } 
void dfs ( int x , int fa )
{
  mx[ x ] = 1; sz[ x ] = 1 , sum[ x ] = 0;
  if ( e[ x ]. size () + ( ! fa ) == 1 ) s[ x ] = 1;
  else s[ x ] = 0;
  for ( auto y : e[ x ] ) if ( y ^ fa )
  {
    dfs ( y , x );
    sz[ x ] += sz[ y ];
    ans += sz[ y ];
    s[ x ] += s[ y ];
    mx[ x ] = max ( mx[ x ] , mx[ y ] + 1 );
  }
}
inline void add ( int & x , int y ) { ( ( x += y ) >= mod ) && ( x -= mod ); }
void get ( int x , int fa )
{
  if ( e[ x ]. size () + ( ! fa ) - 1 == 0 )
  {
    f[ x ][ 1 ] = 1;
    return;
  }
  int tot = 0;
  for ( auto y : e[ x ] ) if ( y ^ fa ) get ( y , x ) , id[ y ] = ++ tot;
  for ( rint j = 0 ; j <= tot + 1 ; j ++ ) for ( rint i = 0 ; i <= n ; i ++ ) g[ j ][ i ] = h[ j ][ i ] = 0;
  g[ 0 ][ 0 ] = 1;
  for ( auto y : e[ x ] ) if ( y ^ fa )
  {
    lim[ y ] = sum[ x ];
    if ( id[ y ] == tot ) break;
    sum[ x ] += mx[ y ];
    if ( id[ y ] == 1 )
    {
      for ( rint l = 1 ; l <= mx[ y ] ; l ++ ) if ( f[ y ][ l ] )
        g[ 1 ][ l ] = f[ y ][ l ];
      continue;
    }
    for ( rint l = 1 ; l <= mx[ y ] ; l ++ ) if ( f[ y ][ l ] )
    {
      for ( rint k = sum[ x ] ; k >= l ; k -- ) if ( g[ id[ y ] - 1 ][ k - l ] )
      {
        add ( g[ id[ y ] ][ k ] , 1ll * g[ id[ y ] - 1 ][ k - l ] * f[ y ][ l ] % mod );
      }
    }
  }
  h[ tot + 1 ][ 0 ] = 1; sum[ x ] = 0;
  for ( rint i = e[ x ]. size () - 1 ; ~ i ; i -- ) if ( e[ x ][ i ] ^ fa )
  {
    int y = e[ x ][ i ];
    for ( rint l = 1 ; l <= mx[ y ] ; l ++ ) if ( f[ y ][ l ] )
    {
      for ( rint k = 0 ; k <= lim[ y ] ; k ++ ) if ( g[ id[ y ] - 1 ][ k ] )
      {
        for ( rint p = 0 ; p <= sum[ x ] ; p ++ ) if ( h[ id[ y ] + 1 ][ p ] )
        {
          int z = 1ll * l * g[ id[ y ] - 1 ][ k ] % mod * h[ id[ y ] + 1 ][ p ] % mod * f[ y ][ l ] % mod * inv[ l + k + p ] % mod;
          add ( f[ x ][ l + 1 ] , z );
          add ( ans , mod - 1ll * z * sz[ y ] % mod );
        }
      }
    }
    sum[ x ] += mx[ y ];
    if ( id[ y ] == 1 ) break;
    if ( id[ y ] == tot )
    {
      for ( rint l = 1 ; l <= mx[ y ] ; l ++ ) if ( f[ y ][ l ] )
        h[ tot ][ l ] = f[ y ][ l ];
      continue;
    }
    for ( rint l = 1 ; l <= mx[ y ] ; l ++ ) if ( f[ y ][ l ] )
    {
      for ( rint k = sum[ x ] ; k >= l ; k -- ) if ( h[ id[ y ] + 1 ][ k - l ] )
      {
        add ( h[ id[ y ] ][ k ] , 1ll * h[ id[ y ] + 1 ][ k - l ] * f[ y ][ l ] % mod );
      }
    }
  }
}
signed main ()
{
  freopen ( "recollector.in" , "r" , stdin );
  freopen ( "recollector.out" , "w" , stdout );
  ios :: sync_with_stdio ( 0 ); cin. tie ( 0 ) , cout. tie ( 0 );
  cin >> c >> t;
  inv[ 0 ] = inv[ 1 ] = 1;
  for ( rint i = 2 ; i < N ; i ++ )
    inv[ i ] = 1ll * inv[ mod % i ] * ( mod - mod / i ) % mod;
  // for ( rint i = 1 ; i <= n ; i ++ )
    // inv[ i ] = 1ll * inv[ i - 1 ] * inv[ i ] % mod;
  while ( t -- )
  {
    cin >> n; for ( rint i = 1 ; i <= n ; i ++ ) e[ i ]. clear (); ans = 0;
    memset ( f , 0 , sizeof f );
    for ( rint i = 1 ; i < n ; i ++ )
    {
      int u , v; cin >> u >> v;
      e[ u ]. push_back ( v );
      e[ v ]. push_back ( u );
    }
    dfs ( 1 , 0 );
    for ( rint x = 1 ; x <= n ; x ++ )
      sort ( e[ x ]. begin () , e[ x ]. end () , [ & ] ( int i , int j ) { return s[ i ] > s[ j ]; } );
    // cout << ans << '\n';
    get ( 1 , 0 );
    cout << ans << '\n';
  }
  return 0;
}