#include "perm.h"
#include <bits/stdc++.h>
#define rint register int
using namespace std;
const int N = 3e4 + 5;
int c , n;
void init ( int c , int t )
{
  :: c = c;
  return;
}
int l[ N ] , r[ N ];
namespace sub1
{
  void find ()
  {
    l[ 0 ] = r[ 0 ] = 0;
    for ( rint i = 1 , x = 1 ; i < n ; i ++ )
    {
      int z = query ( 0 , i );
      if ( z > x )
      {
        l[ x ] = r[ x ] = i;
        for ( rint j = x + 1 ; j < z ; j ++ )
          l[ j ] = 0 , r[ j ] = i;
        x = z;
      }
    }
  }
}
namespace sub2
{
  void find ()
  {
    int z , p;
    for ( rint i = 0 , x = 0 ; i < n ; i ++ )
    {
      z = query ( 0 , i );
      if ( z > x )
      {
        l[ x ] = r[ x ] = i;
        if ( ! x ) p = i;
        for ( rint i = x + 1 ; i < z ; i ++ )
          l[ i ] = r[ i ] = -- p;
        x = z;
      }
    } 
    return;
  }
}
namespace sub3
{
  void find ( int x , int l , int r )
  {
    if ( x == n ) return;
    if ( ! x )
    {
      int l = 0 , r = n - 1 , ans = 0;
      while ( l <= r ) 
      {
        int mid = l + r >> 1;
        if ( query ( 0 , mid ) ) ans = mid , r = mid - 1;
        else l = mid + 1; 
      }
      :: l[ 0 ] = :: r[ 0 ] = ans;
      find ( 1 , ans , ans );
      return;
    }
    int z1 = ( ! l ? 0 : query ( 0 , r ) ) , z2 = ( r == n - 1 ? 0 : query ( l , n - 1 ) );
    if ( z1 > x )
    {
      int L = 0 , R = l - 1 , ans = 0 , q = 0;
      while ( L <= R )
      {
        int mid = L + R >> 1 , z;
        if ( ( z = query ( mid , r ) ) > x ) q = z , ans = mid , L = mid + 1;
        else R = mid - 1; 
      }
      :: l[ x ] = :: r[ x ] = ans;
      for ( rint i = x + 1 ; i < q ; i ++ ) :: l[ i ] = ans , :: r[ i ] = r;
      find ( q , ans , r );
      return; 
    }
    else
    {
      int L = r + 1 , R = n - 1 , ans = 0 , q = 0;
      while ( L <= R )
      {
        int mid = L + R >> 1 , z;
        if ( ( z = query ( l , mid ) ) > x ) q = z , ans = mid , R = mid - 1;
        else L = mid + 1; 
      }
      :: l[ x ] = :: r[ x ] = ans;
      for ( rint i = x + 1 ; i < q ; i ++ ) :: l[ i ] = l , :: r[ i ] = ans;
      find ( q , l , ans );
      return; 
    }
  }
}
int f[ N ];
namespace other
{
  void find ( )
  {
    for ( rint i = 1 ; i <= n ; i ++ ) f[ i ] = 0;
    if ( 1 )
    {
      int l = 0 , r = n - 1 , ans = 0;
      while ( l <= r ) 
      {
        int mid = l + r >> 1;
        if ( f[ mid ] = query ( 0 , mid ) ) ans = mid , r = mid - 1;
        else l = mid + 1; 
      }
      :: l[ 0 ] = :: r[ 0 ] = ans;
    }
    int l = :: l[ 0 ] , r = :: r[ 0 ]; bool vis = 1;
    for ( rint x = 1 ; x < n ; )
    {
      // cerr << x << ' ' << l << ' ' << r << '\n';
      if ( f[ r ] > x )
      {
        int z = 0;
        while ( ( z = query ( -- l , r ) ) <= x );
        // if ( x == 1 ) cerr << z << ' ' << l << ' ' << r << '\n';
        :: l[ x ] = :: r[ x ] = l;
        for ( rint i = x + 1 ; i < z ; i ++ ) :: l[ i ] = l , :: r[ i ] = r; 
        x = z;
      }
      else
      {
        while ( r + 1 < n && ( f[ r + 1 ] = query ( 0 , r + 1 ) ) <= x ) r ++;
        r ++;
        // cerr << x << ' ' << r << '\n';
        :: l[ x ] = :: r[ x ] = r;
        int z = query ( l , r );
        for ( rint i = x + 1 ; i < z ; i ++ ) :: l[ i ] = l , :: r[ i ] = r; 
        x = z;
      }
    } 
    // for ( rint i = r + 1 , x = f[ l ] ; i < n ; i ++ )
    // {
    //   int z = query ( 0 , i );
    //   if ( z > x )
    //   {
    //     :: l[ x ] = :: r[ x ] = i;
    //     for ( rint j = x + 1 ; j < z ; j ++ ) :: r[ j ] = i;
    //     x = z;
    //   }
    // }
    // for ( rint i = l - 1 , x = query ( l , n - 1 ) ; ~ i ; i -- )
    // {
    //   int z = query ( i , n - 1 );
    //   // if ( i == 3 ) cerr << x << ' ' << z << '\n';
    //   if ( z > x )
    //   {
    //     :: l[ x ] = :: r[ x ] = i;
    //     for ( rint j = x + 1 ; j < z ; j ++ ) :: l[ j ] = i;
    //     x = z;
    //   }
    // }
  }
}
int id[ N ];
priority_queue < pair < int , int > , vector < pair < int , int > > , greater < pair < int , int > > > q;
vector < int > a;
vector < int > perm ( int n )
{ 
  :: n = n;
  if ( c == 9 || c == 10 ) sub1 :: find ( );
  else if ( c == 11 || c == 12 ) sub2 :: find ( );
  else if ( c == 13 || c == 14 ) sub3 :: find ( 0 , 0 , 0 );
  else other :: find ( );
  for ( rint i = 0 ; i < n ; i ++ ) id[ i ] = i;
  sort ( id , id + n , [ & ] ( int i , int j ) { return l[ i ] != l[ j ] ? l[ i ] < l[ j ] : r[ i ] < r[ j ]; } );
  a. clear (); a. resize ( n );
  // for ( rint i = 0 ; i < n ; i ++ )
  //   cerr << l[ i ] << ' ' << r[ i ] << '\n';
  for ( rint x = 0 , j = 0 ; x < n ; x ++ )
  {
    while ( j < n && l[ id[ j ] ] == x ) q. push ( { r[ id[ j ] ] , id[ j ] } ) , j ++;
    a[ x ] = q. top (). second; q. pop ();
  }
  // a. clear ();
  return a;
}