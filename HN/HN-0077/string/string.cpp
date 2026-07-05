#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5e3+5 , mod = 998244353 ;
int T , n , k ;
string s ;
bool check( int num )
{
    int sum = -1 ;
    for( int i = 0 ; i < n ; i ++ )
    {
        int ff = 0 ;
        for( int nk = i , f = 0 ; nk < n ; nk ++ , f ++ )
        {
            if( s[nk] < s[f] ) ff = 1 ;
            if( ff || ( s[nk] == s[f] ) ) sum ++ ;
            if( !ff && s[nk] > s[f] ) break ;
        }
    }
    if( n == 1 && s[0] == '0' && num >= 1 ) return false ;
    else if( num < sum ) return false ;
    return true ;
}
void solvea()
{
    cin >> T ;
    while( T -- )
    {
        cin >> n >> k ; 
        cin >> s ;
        if( !check( k ) ) { cout << "Impossible\n" ; continue ;}
        string ans ;
        int minx = 91 ;
        for( int i = 1 ; i < (1<<16) ; i ++ )
        {
            string now = "" ;
            int ni = i , pl = 0 ;
            while( ni ) now = (char)(ni%2+'0') + now , ni /= 2 , pl ++ ;
            for( int j = pl ; j <= 15 ; j ++ )//len_now
            {
                int sum = 0 ;
                for( int nk = 0 ; nk < j ; nk ++ )//di yi wei
                {
                    int ff = 0 , jj = 0 ;
                    for( int kk = nk ; kk < j ; kk ++ )
                    {
                        if( jj >= n-1 )
                        {
                            if( ff || ( jj == n-1 && now[kk] < s[jj] ) ) sum ++ , ff = 1 ;
                            else break ;
                        }
                        else{
                            if( now[kk] < s[jj] ) ff = 1 ;
                            if( ff || ( now[kk] == s[jj] ) ) sum ++ ;
                            if( !ff && now[kk] > s[jj] ) {break ;}//jj->j 1.5 hour 
                        }
                        jj ++ ;
                    }
                }
                if( sum == k && now.find( s ) != -1 )
                {
                    if( j < minx ) minx = j , ans = now ;
                }
                else if( j >= minx ) break ;
                else now = "0" + now ;
            }
        }
        cout << ans << "\n" ;
    }
}
signed main(){
    freopen( "string.in" , "r" , stdin ) ;
    freopen( "string.out" , "w" , stdout ) ;
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int c ;
    cin >> c ;
    solvea() ;
    return 0;
}
//Win@2026SX_Day1#AK!