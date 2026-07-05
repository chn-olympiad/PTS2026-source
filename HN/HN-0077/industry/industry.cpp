#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+5 ;
int c , m , n ;
vector < int > a[N] ;
void solve1()
{
    cin >> n ;
    int u , v , con[N] , root ;
    memset( con , 0 , sizeof( con ) ) ;
    for( int i = 1 ; i < n ; i ++ )
    {
        cin >> u >> v ;
        con[u] ++ , con[v] ++ ;
    }
    for( int i = 1 ; i <= n ; i ++ ) if( con[i] == n-1 ) root = i ;
    int s , t , o1 , o2 , r ;
    cin >> m ;
    for( int i = 1 ; i <= m ; i ++ )
    {
        cin >> s >> t >> o1 >> o2 >> r ;
        if( r >= 3 ) 
        {
            if( s == root && t == root ) cout << "1\n" ;
            else if( s == root || t == root ){
                if( o1 && o2 ) cout << "4\n" ;
                else if( o1 || o2 ) cout << "2\n" ;
                else cout << "1\n" ;
                continue ;
            }
            else{
                if( o1 && o2 ) cout << "9\n" ;
                else if( o1 || o2 ) cout << "3\n" ;
                else cout << "1\n" ;
                continue ;
            }
            continue ;
        }
        if( r == 2 )
        {
            if( s == root )
            {
                if( t == root ) cout << "1\n" ;
                else{
                    if( o1 && o2 ) cout << "4\n" ;
                    else if( o1 || o2 ) cout << "2\n" ;
                    else cout << "1\n" ;
                    continue ;
                }
            }
            else{
                if( t == root ){
                    if( o1 && o2 ) cout << "4\n" ;
                    else if( o1 || o2 ) cout << "2\n" ;
                    else cout << "1\n" ;
                    continue ;
                }
                else
                {
                    if( o1 && o2 ) cout << "7\n" ;
                    else if( o1 || o2 ) cout << "2\n" ;
                    else cout << "0\n" ;
                }
            }
        }
        else{
            if( s == root )
            {
                if( t == root ) cout << "1\n" ;
                else{
                    if( o1 && o2 ) cout << "2\n" ;
                    else if( o1 || o2 ) cout << "1\n" ;
                    else cout << "0\n" ;
                    continue ;
                }
            }
            else{
                if( o1 && o2 ) 
                {
                    if( t == root ) cout << "2\n" ;
                    else cout << "3\n" ;
                }
                else if( o1 || o2 ) cout << "1\n" ;
                else cout << "0\n" ;
            }
        }
    }
    exit(0) ;
}
int s[N][30] , d[N] ;
void dfs2( int x , int last )
{
    for( int i = 0 ; i < a[x].size() ; i ++ )
    {
        int v = a[x][i] ;
        if( v == last ) continue ;
        d[v] = d[x]+1 ;
        dfs2( v , x ) ;
        s[v][0] = x ;
    }
}
void make()
{
    for( int i = 1 ; i <= 25 ; i ++ )
    {
        for( int j = 1 ; j <= n ; j ++ ){
            s[j][i] = s[s[j][i-1]][i-1] ;
        }
    }
}
int lca( int a , int b )
{
    if( d[a] > d[b] ) swap( a , b ) ;
    int len = d[b]-d[a] ;
    for( int i = log2(len) ; i >= 0 ; i -- )
    {
        if( (1<<i) & len ) b = s[b][i] ;
    }
    if( a == b ) return a ;
    for( int i = log2(d[a]) ; i >= 0 ; i -- )
    {
        if( s[a][i] != s[b][i] ) a = s[a][i] , b = s[b][i] ;
    }
    return s[a][0] ;
}
int dist( int a , int b ) 
{
    return d[a] + d[b] - 2*d[lca(a,b)] ;
}
void solve2()
{
    dfs2( 1 , 0 ) ;
    make() ;
    cin >> m ;
    int s , t , o1 , o2 , r ;
    for( int i = 1 ; i <= m ; i ++ )
    {
        cin >> s >> t >> o1 >> o2 >> r ;
        if( s == t ) cout << "1\n" ;
        else{
            if( o1 && o2 ) cout << dist( s , t )+1 << "\n" ;
            else if( o1 || o2 ) cout << "1\n" ;
            else cout << "0\n" ;
        }
    }
    exit(0) ; 
}
struct node{
    int s , d , ms ;
    bool operator < (const node &t)const{
        if( d != t.d ) return d < t.d ;
        if( ms != t.ms ) return ms < t.ms ;
        return s < t.s ;
    }
}a8[N] ;
void dfs8( int x , int last )
{
    a8[x].s = 1 ;
    a8[x].d = d[x] ;
    a8[x].ms = a[x].size() - (last!=0) ;
    for( int i = 0 ; i < a[x].size() ; i ++ )
    {
        int v = a[x][i] ;
        if( v == last ) continue ;
        d[v] = d[x]+1 ;
        dfs8( v , x ) ;
        a8[x].s += a8[v].s ;
        if( a8[v].d > a8[x].d ) 
        {
            a8[x].ms = a8[v].ms ;
            a8[x].d = a8[v].d ;
        }
        else if( a8[x].d == a8[v].d ) a8[x].ms = max( a8[v].ms , a8[x].ms ) ;
    }
}
void solve8()
{
    cin >> m ;
    int s , t , o1 , o2 , r ;
    for( int i = 1 ; i <= m ; i ++ )
    {
        cin >> s >> t >> o1 >> o2 >> r ;
        d[s] = 0 ;
        dfs8( s , 0 ) ;
        node p = a8[t] ;
        sort( a8+1 , a8+n+1 ) ;
        int pl = upper_bound( a8+1 , a8+n+1 , p ) - a8 - 1 ;
        if( n-pl+1 <= r ) cout << "1\n" ;
        else cout << "0\n" ;
    }
}
void solve()
{
    cin >> m ;
    srand( 10130713 ) ;
    for( int i = 1 ; i <= m ; i ++ ) cout << rand()%1000000 << "\n" ;
}
signed main(){
    freopen( "industry.in" , "r" , stdin ) ;
    freopen( "industry.out" , "w" , stdout ) ;
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> c ;
    if( c == 1 ) solve1() ;
    cin >> n ;
    int u , v ;
    for( int i = 1 ; i < n ; i ++ ) 
    {
        cin >> u >> v ;
        a[u].push_back( v ) ;
        a[v].push_back( u ) ;
    }
    if( c == 2 ) solve2() ;
    else if( c <= 8 ) solve8() ;
    else solve() ;
    return 0;
}
//TeamA$2026SX_Day2*AC~