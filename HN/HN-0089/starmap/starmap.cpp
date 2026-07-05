#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
#define rint register int
const int N = 505 , M = 4e5 + 5;
int c , n , m , k;
bool vis[ N ][ N ] , id[ 20 ][ 20 ];
void init ( int c , int t ) 
{
  :: c = c;
  int tot = 0;
  for ( rint i = 1 ; i <= n ; i ++ )
  {
    for ( rint j = i + 1 ; j <= n ; j ++ )
    {
      id[ i ][ j ] = tot;
    }
  }
  return;
}
namespace sub1
{
  bitset < 160 > v , d[ 160 ]; int z[ 160 ];
  vector < int > out;
  void main ()
  {
    for ( rint i = 0 ; i < 160 ; i ++ ) d[ i ] = 0 , z[ i ] = 0;
    for ( rint i = 0 ; i < 1 << n ; i ++ ) if ( __builtin_popcount ( i ) == k )
    {
      // cerr << i << '\n';
      v = 0;
      for ( rint j = 1 ; j <= n ; j ++ ) if ( i >> j - 1 & 1 )
        for ( rint k = j + 1 ; k <= n ; k ++ ) if ( i >> k - 1 & 1 )
          v[ id[ j ][ k ] ] = 1;
      bool tag = 0;
      for ( rint j = 1 ; j <= n ; j ++ )
      {
        for ( rint k = j + 1 ; k <= n ; k ++ ) if ( v[ id[ j ][ k ] ] )
        {
          if ( z[ id[ j ][ k ] ] )
          {
            v ^= d[ id[ j ][ k ] ];
            continue;
          }
          z[ id[ j ][ k ] ] = i;
          d[ id[ j ][ k ] ] = v;
          tag = 1;
          break;
        }
        if ( tag ) break;
      }
    }
    out. clear ();
    int ans = 0;  v = 0;
    for ( rint i = 1 ; i <= n ; i ++ )
    {
      for ( rint j = i + 1 ; j <= n ; j ++ ) if ( vis[ i ][ j ] )
      {
        v[ id[ i ][ j ] ] = 1;
      }
    }
    bool tag = 0;
    for ( rint j = 1 ; j <= n ; j ++ )
    {
      for ( rint k = j + 1 ; k <= n ; k ++ ) if ( v[ id[ j ][ k ] ] )
      {
        if ( z[ id[ j ][ k ] ] )
        {
          v ^= d[ id[ j ][ k ] ];
          continue;
        }
        z[ id[ j ][ k ] ] = 1e9;
        d[ id[ j ][ k ] ] = v;
        tag = 1;
        break;
      }
      if ( tag ) break;
    }
    for ( rint j = 1 ; j <= n ; j ++ )
    {
      for ( rint k = j + 1 ; k <= n ; k ++ ) if ( z[ id[ j ][ k ] ] )
      {
        ans ++;
      }
    }
    report ( ans );
  }
}
void starmap ( int n , int m , int k , int p , vector < int > u , vector < int > v ) 
{
  :: n = n , :: m = m , :: k = k;
  for ( rint i = 1 ; i <= n ; i ++ ) 
    for ( rint j = 1 ; j <= n ; j ++ )
      vis[ i ][ j ] = 0;
  for ( rint i = 0 ; i < m ; i ++ )
  {
    int x = u[ i ] , y = v[ i ];
    if ( x > y ) swap ( x , y );
    vis[ x ][ y ] = 1;
  }
  if ( c <= 4 ) sub1 :: main ();
}
