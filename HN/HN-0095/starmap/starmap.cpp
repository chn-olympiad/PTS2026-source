# include "starmap.h"
# include <bits/stdc++.h>
# define pb push_back
using namespace std ; 
constexpr int N = 505 ; 
bool g[N][N] ; 
void init ( int c , int t ) {
    return ;
}
void starmap( int n , int m , int k , int p , std::vector < int > u , std::vector < int > v ) {
    int ans = 0 ; 
    for ( int i = 0 ; i < m ; ++ i ) g[u[i]][v[i]] = g[v[i]][u[i]] = 1 ; 
    vector < vector < int > > inv ; 
    for ( int i = 1 ; i <= n ; ++ i ) {
        for ( int j = 1 ; j <= n ; ++ j ) {
            for ( int k = 1 ; k <= n ; ++ k ) {
                if ( i == j || j == k || i == k ) continue ; 
                if ( g[i][j] + g[j][k] + g[k][i] <= 1 && inv.size() < p ) {
                    g[i][j] ^= 1 , g[j][k] ^= 1 , g[k][i] ^= 1 ; 
                    g[j][i] ^= 1 , g[k][j] ^= 1 , g[i][k] ^= 1 ; 
                    inv.pb ( { i , j , k } ) ; 
                }
            }
        }
    }
    for ( int i = 1 ; i <= n ; ++ i ) for ( int j = i ; j <= n ; ++ j ) ans += g[i][j] ; 
    report ( ans ) ; 
    for ( auto x : inv ) invert ( x ) ;
    return ; 
}

