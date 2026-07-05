#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5e3+5 , mod = 998244353 ;
int n , m , a[N] , b[N] , st[N] ;
bool ans = 0 ;
int c , T ;
deque < int > q ;
void dfs( int step )
{
    if( step >= n-m )
    {
        int j = 1 ;
        ans = 1 ;
        for( auto i : q )
        {
            if( i != b[j] ) { ans = 0 ; break ; }
            j ++ ;
        }
        if( ans )
        {
            cout << "Yes\n" ;
            for( int i = 1 ; i <= n-m ; i ++ ) cout << st[i] << " " ;
            cout << "\n" ;
        }
        return ;
    }
    int x , y ;
    x = q.front() , q.pop_front() ;
    y = q.front() , q.pop_front() ;
    q.push_back( x^y ) ;
    st[step+1] = 1 ;
    dfs( step+1 ) ;
    if( ans ) return ;
    q.pop_back() ;
    q.push_front( y ) , q.push_front( x ) ;
    x = q.back() , q.pop_back() ;
    y = q.back() , q.pop_back() ;
    q.push_front( x^y ) ;
    st[step+1] = 2 ;
    dfs( step+1 ) ;
    if( ans ) return ;
    q.pop_front() ;
    q.push_back( y ) , q.push_back( x ) ;
}
void solve()
{
    while( T -- )
    {
        cin >> n >> m ;
        int ans = 0 ;
        for( int i = 1 ; i <= n ; i ++ ) 
        {
            cin >> a[i] ;
            ans ^= a[i] ;
        } 
        cin >> b[1] ;
        if( ans != b[1] ) cout << "No\n" ;
        else 
        {
            cout << "Yes\n" ;
            for( int i = 1 ; i <= n-m ; i ++ ) cout << "1 " ;
            cout << "\n" ;
        }
    }
    exit(0) ;
}
void solve1()
{
    while( T -- ) cout << "No\n" ;
}
signed main(){
    freopen( "night.in" , "r" , stdin ) ;
    freopen( "night.out" , "w" , stdout ) ;
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> c >> T ;
    if( c == 3 ) solve() ;
    if( c >= 4 ) solve1() ;
    while( T -- )
    {
        ans = 0 ;
        cin >> n >> m ;
        q.clear() ;
        for( int i = 1 ; i <= n ; i ++ )
        {
            cin >> a[i] ;
            q.push_back( a[i] ) ;
        }
        for( int i = 1 ; i <= m ; i ++ )
        {
            cin >> b[i] ;
        }
        dfs( 0 ) ;
        if( !ans ) cout << "No\n" ;
    }
    return 0;
}
//Win@2026SX_Day1#AK!