#include<bits/stdc++.h>
using namespace std;
#include "perm.h"
const int N = 3e4+5 ;
bool f[N] ;
int a[N] ;
void init( int c , int t )
{
    return ;
}

vector<int> perm( int n )
{
    memset( f , 0 , sizeof( f ) ) ;
    vector < int > ans( n ) ;
    set < int > s ;
    for( int i = 0 ; i < n ; i ++ ) s.insert( i ) ;
    int last = n+5 , sign = n+5 ;
    int l = 1 , r = n-1 ;
    for( ; l <= r ; l ++ )
    {
        int num = query( l , r ) ;
        if( num != last )
        {
            if( f[num] ) continue ;
            ans[l-1] = num ;
            s.erase( num ) ;
            if( num == 0 ) break ; 
            last = num ;
        }
        else a[l-1] = num+1 ;
    }
    r = n-2 ;
    int pl = l-1 ;
    l = 0 , last = n+5 ;
    for( ; r >= pl ; r -- )
    {
        int num = query( l , r ) ;
        if( num != last )
        {
            if( f[num] ) continue ;
            ans[r+1] = num ;
            s.erase( num ) ;
            last = num ;
        }
        else a[r+1] = num+1 ;
    }
    sign = n-1 ;
    for( int i = 0 ; i < n ; i ++ )
    {
        if( i != pl && !ans[i] )
        {
            auto x = s.lower_bound( a[i] ) ;
            ans[i] = *x ;
            s.erase( x ) ;
        }
    }
    return ans ;
}
//TeamA$2026SX_Day2*AC~
//I love STL_set !!!
//time:11:12