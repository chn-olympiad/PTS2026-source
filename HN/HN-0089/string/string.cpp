#include <bits/stdc++.h>
using namespace std;
#define rint register int 
const int N = 2e5 + 5;
int c , t , n , k;
string s;
namespace sub1
{
  int count ( string a )
  {
    int k = 0;
    for ( rint i = 0 ; i < a. size () ; i ++ )
    {
      string b;
      for ( rint j = i ; j < a. size () ; j ++ )
      {
        b += a[ j ];
        if ( b < s )
          k ++;
      }
    }
    return k;
  }
  string ts ( int x , int n ) 
  {
    string s;
    for ( rint i = n ; ~ i ; i -- )
      s += ( char ) ( ( x >> i & 1 ) + '0' );
    return s;
  }
  void solve ( )
  {
    int mn = 1e9; string ans;
    for ( rint i = 0 ; i <= 14 - n ; i ++ )
    {
      for ( rint s1 = 0 ; s1 < 1 << i ; s1 ++ )
      {
        string a1 = ts ( s1 , i ); 
        if ( count ( s + a1 ) == k )
        {
          if ( mn > i ) mn = i , ans = s + a1;
        }
        if ( count ( a1 + s ) == k )
        {
          if ( mn > i ) mn = i , ans = a1 + s;
        }
        for ( rint j = 0 ; i + j <= 14 - n ; j ++ )
        {
          for ( rint s2 = 0 ; s2 < 1 << j ; s2 ++ )
          {
            string a2 = ts ( s2 , j ); 
            if ( count ( a1 + s + a2 ) == k )
            {
              if ( mn > i + j ) mn = i + j , ans = a1 + s + a2;
            } 
          }
        }
      }
    }
    if ( mn == 1e9 ) cout << "Impossible\n";
    else cout << ans << '\n';
  }
  void main ()
  {
    while ( t -- )
    {
      cin >> n >> k >> s;
      // cerr << count ( "10" );
      solve ( );
    }
  }
}
namespace sub2
{
  void main ()
  {
    while ( t -- ) 
    {
      cin >> n >> k >> s;
      if ( ( n == 1 && k ) || k < n * ( n + 1 ) / 2 - 1 ) 
      {
        cout << "Impossible\n";
        continue;
      }
      int mn = 1e9; string ans; k -= n * ( n + 1 ) / 2 - 1;
      for ( rint i = 0 ; i <= 2000 - n ; i ++ )
      {
        if ( i ) s += '0';
        int lim = k - i * ( n - 1 );
        if ( lim < 0 ) break;
        string c; c = "";
        while ( lim )
        {
          int i;
          for ( i = 1 ; i < n && i * ( i + 1 ) <= 2 * lim ; i ++ ); i --;
          lim -= i * ( i + 1 ) / 2;
          c += '1';
          while ( i ) c += '0' , i --;
        }
        if ( mn > s. size () + c. size () ) mn = s. size () + c. size () , ans = s + c;
      }
      if ( mn == 1e9 ) 
      {
        cout << "Impossible\n";
        continue;
      }
      cout << ans << '\n';
    }
  }
}
namespace sub3
{
  string f[ 101 ][ 2001 ];
  void main ()
  {
    f[ 1 ][ 1 ] = '0';
    f[ 1 ][ 0 ] = '1';
    for ( rint j = 2 ; j <= 70 ; j ++ )
    {
      for ( rint i = 1 ; i <= 2000 ; i ++ )
      {
        int lim = i;
      }
    }
    while ( t -- ) 
    {
      cin >> n >> k >> s;
      if ( k < n * ( n + 1 ) / 2 - 1 ) 
      {
        cout << "Impossible\n";
        continue;
      }
      int mn = 1e9; string ans; k -= n * ( n + 1 ) / 2 - 1;
      for ( rint i = 0 ; i <= 60 ; i ++ )
      {
        // if ( i ) s += '0';
        int lim = k - i * ( 2 * n + i + 1 ) / 2;
        // if ( i == 47 ) cerr << lim << '\n';
        if ( lim < 0 ) break;
        // if ( lim == 0 ) 
        // {
        //   if ( mn > s. size () ) mn = s. size () , ans = s;
        //   break;
        // }
        for ( rint j = 0 ; j <= 60 ; j ++ )
        {
          int lim2 = lim - j * ( n - 1 ); lim2 -= j * i;
          if ( lim2 < 0 ) break;
          for ( rint k = 0 ; k <= 60 ; k ++ )
          {
            int lim3 = lim2 - k * ( n - 1 ) - k * ( k + 1 ) / 2 - k * i;
            // if ( i == 47 && j == 0 && k == 8 ) cerr << lim3 << '\n'; 
            if ( lim3 < 0 ) break;
            for ( rint l = 0 ; l <= 60 ; l ++ )
            {
              int lim4 = lim3 - ( n - 1 + i + k ) * l - ( l >= n ? ( l - n + 1 ) * ( n - 1 ) + n * ( n - 1 ) / 2 : l * ( l + 1 ) / 2 );
              if ( lim4 < 0 ) break;
              if ( lim4 == 0 )
              {
                if ( mn > i + j + k + l + n )
                {
                  mn = i + j + k + l + n;
                  ans = "";
                  int z = i; while ( z -- ) ans += '0';
                  ans += s;
                  z = j;
                  while ( z -- ) ans += '1';
                  z = k;
                  while ( z -- ) ans += '0';
                  z = l;
                  while ( z -- ) ans += '1';
                }
              } 
            }
          }
        }
      }
      if ( mn == 1e9 ) 
      {
        cout << "Impossible\n";
        continue;
      }
      cout << ans << '\n';
    }
  }
}
signed main ()
{
  freopen ( "string.in" , "r" , stdin );
  freopen ( "string.out" , "w" , stdout );
  ios :: sync_with_stdio ( 0 ); cin. tie ( 0 ) , cout. tie ( 0 );
  cin >> c >> t;
  if ( 1 <= c && c <= 3 ) return sub1 :: main () , 0;
  if ( 4 <= c && c <= 6 ) return sub2 :: main () , 0;
  sub3 :: main ();
  return 0;
}