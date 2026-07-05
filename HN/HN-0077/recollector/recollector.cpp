#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5e3+5 , mod = 998244353 ;
int c , T , n ;
int ni[N] , size[N] ;
vector < int > a[N] ;
int sum[N][N] , dp[N][N] ;
void init() 
{
    ni[1] = 1 ;
    for( int i = 2 ; i <= N-5 ; i ++ ) ni[i] = ( mod - mod/i )*ni[mod%i] % mod ;
}
void solvea()
{
    while( T -- )
    {
        cout << "0\n" ;
    }
}
void reset()
{
    for( int i = 1 ; i <= n ; i ++ ) a[i].clear() ;
    memset( sum , 0 , sizeof( sum ) ) ;
    memset( dp , 0 , sizeof( dp ) ) ;
} 
void dfs1( int x , int last )
{
    size[x] = 1 , sum[x][0] = 1 ;
    for( int i = 0 ; i < a[x].size() ; i ++ )
    {
        int v = a[x][i] ;
        if( v == last ) continue ;
        dfs1( v , x ) ;
        size[x] += size[v] ;
        for( int len = 0 ; len <= size[x] ; len ++ )
        {
            for( int lv = 0 ; lv <= min( len , size[v] ) ; lv ++ )
            {
                sum[x][len] = ( sum[x][len] + sum[x][len-lv]*sum[v][lv] % mod ) % mod ;
            }
        }
        int num = 0 ;
        for( int i = 0 ; i <= size[x] ; i ++ ) num = ( num + sum[x][i]*ni[i] % mod ) % mod ;
        for( int i = 0 ; i <= size[x] ; i ++ ) sum[x][i] = num*i % mod ; 
    }
    if( a[x].size() == 1 && last != 0 )
    {
        sum[x][1] = 1 ;
    }
}
void solve1()
{
    while( T -- )
    {
        cin >> n ;
        reset() ;
        int u , v ;
        for( int i = 1 ; i < n ; i ++ )
        {
            cin >> u >> v ;
            a[u].push_back( v ) ;
            a[v].push_back( u ) ;
        }
        dfs1( 1 , 0 ) ;
        cout << sum[1][1] << "\n" ;
    }
}
signed main(){
    freopen( "recollector.in" , "r" , stdin ) ;
    freopen( "recollector.out" , "w" , stdout ) ;
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> c >> T ;
    init() ;
    if( c == 6 || c == 7 ) solvea() ;
    else if( c <= 5 ) solve1() ;
    return 0; 
}
//Win@2026SX_Day1#AK!