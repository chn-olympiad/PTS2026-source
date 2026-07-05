#include "starmap.h"
#include <iostream>
#include <bitset>

#define ll int
#define maxn 507

using namespace std;

void init(int c, int t) {
    return;
}

int e[maxn][maxn] , tot , ans[maxn * maxn][10] , d[maxn]; //bitset< 70 >C , e2[maxn];

void work( int k )
{
    k += 2;
    while( 1 ) {
        ll o = 0;
        for( int i = 1 ; i <= k ; ++i )
            for( int j = i + 1 ; j <= k ; ++j ) {
                ll o = 0;
                for( int l = 1 ; l <= k ; ++l )
                    for( int l2 = l + 1 ; l2 <= k ; ++l2 )
                        if( l != i && l != j && l2 != i && l2 != j )
                            o += e[l][l2];
                if( ( k - 2 ) * ( k - 3 ) / 2 - 2 * o > 0 ) {
                    for( int l = 1 ; l <= k ; ++l )
                    for( int l2 = l + 1 ; l2 <= k ; ++l2 )
                        if( l != i && l != j && l2 != i && l2 != j )
                            e[l][l2] ^= 1;
                    ++tot; ll cnt = 0;
                    for( int l = 1;  l <= k ; ++l )
                        if( l != i && l != j )
                            ans[tot][++cnt] = l;
                    o = 1;
                }
            }
        if( !o ) break;
    }
}

void F( ll s1 ,ll s2 , ll s3 )
{
    d[s1] -= e[s1][s2] + e[s1][s3];
    d[s2] -= e[s1][s2] + e[s2][s3];
    d[s3] -= e[s1][s3] + e[s2][s3];
    e[s1][s2] ^= 1; e[s2][s1] ^= 1;
    e[s1][s3] ^= 1; e[s3][s1] ^= 1;
    e[s2][s3] ^= 1; e[s3][s2] ^= 1;
    d[s1] += e[s1][s2] + e[s1][s3];
    d[s2] += e[s1][s2] + e[s2][s3];
    d[s3] += e[s1][s3] + e[s2][s3];
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for( int i = 1 ; i <= n ; ++i )
        for( int j = 1 ; j <= n ; ++j ) e[i][j] = 0;
    for( int i = 0 ; i < m ; ++i ) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    for( int i = 1 ; i <= n ; ++i ) {
        d[i] = 0;
        for( int j = 1 ; j <= n ; ++j ) d[i] += e[i][j];
    }
    tot = 0;
    while( 1 ) {
        ll o = 0;
        for( int i =1 ; i <= n ; ++i )
            if( n - 1 - d[i] >= 2 ) {
                ll s1 = -1;
                for( int j = 1 ; j <= n ; ++j )
                    if( j != i && !e[i][j] ) {
                        if( s1 == -1 ) s1 = j;
                        else {
                            F( s1 , i , j );
                            ans[++tot][1] = s1;
                            ans[tot][2] = i; ans[tot][3] = j;
                            s1 = -1;
                        }
                    }
                o = 1;
            }
        if(!o ) break;
    }
    ll sum = 0;
    for( int i = 1 ; i <= n ; ++i )
        for( int j = i + 1 ; j <= n ; ++j )
            if( e[i][j] )
                sum ++;
    report( sum );
    for( int i = 1 ;i <= tot ; ++i ) {
        vector< int >f; f.clear();
        for( int j = 1 ; j <= k ; ++j ) f.push_back( ans[i][j] );
        invert( f );
    }
}
