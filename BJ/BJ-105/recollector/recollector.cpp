#include <iostream>
#include <vector>

#define ll long long
#define maxn 5007
#define M 998244353

using namespace std;

ll c , t , n , ans , fa[maxn] , f[maxn][maxn] , sz[maxn] , g[maxn] , h[maxn] , h2[maxn] , iv[maxn];
vector< int >v[maxn];

ll fp( ll s1 , ll s2 )
{
    ll sum =1 ;
    while( s2 ) {
        if( s2 % 2 ) sum = sum * s1 % M;
        s1 = s1 * s1 % M; s2 /= 2;
    }
    return sum;
}

void dfs( int k )
{
    for( int i = 0 ; i < v[k].size() ; ++i ) if( v[k][i] != fa[k] ) { fa[v[k][i]] = k; dfs( v[k][i] ); }
    for( int i = 0 ;i  <= n ; ++i ) g[i] = 0;
    g[0] = 1; sz[k] = 1;
    if( v[k].size() == 1 ) {
        f[k][1] = 1; return;
    }
    for( int i = 0 ; i<v[k].size() ; ++i ) {
        if( v[k][i] != fa[k] ) {
            for( int j = 0 ; j <= sz[k] + sz[v[k][i]] ; ++j ) h[j] = 0;
            for( int j = 0 ; j <= sz[k] ; ++j )
                for( int l = 0 ; l <= sz[v[k][i]] ; ++l )
                    h[j + l] = ( h[j + l] + g[j] * f[v[k][i]][l] ) % M;
            sz[k] += sz[v[k][i]];
            for( int j = 0 ; j <= sz[k] ; ++j ) g[j] = h[j];
        }
    }
    for( int i = 0 ; i <v[k].size() ; ++i )
        if( v[k][i] != fa[k] ) {
            ll to = v[k][i] , mx = -1;
            for( int j = 0 ; j <= sz[k] ; ++j ) h[j] = g[j] , h2[j] = 0;
            for( int j = 0 ; j<= sz[v[k][i]] ; ++j ) if( f[to][j] ) mx = j;
            if( mx != 0 ) {
                ll w = fp( f[to][mx] , M - 2 );
                for( int j = sz[k] - sz[v[k][i]] + mx ; j>= mx ; --j ) {
                    h2[j - mx] = w * h[j] % M;
                    for( int k = 0 ; k <= mx ; ++k )
                        h[j - mx + k] = ( h[j - mx + k] - f[to][k] * h2[j - mx] % M + M ) % M;
                }
            }
            for( int j = 0 ; j <= sz[v[k][i]] ; ++j ) {
                ll s = 0;
                for( int l = 0 ; l <= sz[k] - sz[v[k][i]] ; ++l )
                    s = ( s + iv[l + j] * (ll)j % M * h2[l] % M ) % M;
                ans =( ans + ( 1 - s + M ) * f[to][j] % M  * sz[v[k][i]] ) % M;
                f[k][j + 1] = ( f[k][j + 1] + s * f[to][j] % M ) % M;
             //   if( k == 2 && s ) cout << to <<" " <<s <<" " <<ans <<" " << ( 1 - s + M ) % M * sz[v[k][i]] % M << "\n";
            }
        }
}

int main()
{
    freopen( "recollector.in" ,"r" , stdin );
    freopen( "recollector.out" , "w" , stdout );
    cin >>c >>t;
    while( t -- ) {
        cin >> n; ans = 0;
        for( int i = 1 ; i < n ; ++i ) {
            ll s1,s2; cin >> s1 >> s2; v[s1].push_back( s2 ); v[s2].push_back( s1 );
        }
        for( int i = 1 ; i <= n ; ++i ) iv[i] = fp( i , M - 2 );
        dfs( 1 );
      //  cout <<fp( 3 , M - 2 ) * 2 % M + 2 << "\n";
        cout << ans <<"\n";
        for( int i = 1 ;i  <= n ; ++i ) v[i].clear();
        for( int i = 1 ; i <= n ; ++i ) for( int j = 0 ; j <= n ; ++j ) f[i][j] = 0;
      //  return 0;
        for( int i = 0 ; i <= n ; ++i ) {
            fa[i] = sz[i] = g[i] = h[i] = h2[i] = 0;
        }
    }
    return 0;
}
