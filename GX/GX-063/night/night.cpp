#include<bits/stdc++.h>
using namespace std ;
const int N = 255 ;
int n , m , a[N] , b[N] ;
void solve() {
    cin >> n >> m ;
    for(int i = 1 ; i <= n ;i  ++ ) cin >> a[i] ;
    for(int i = 1 ; i <= m ; i ++ ) cin >> b[i] ;
    if(n <= 16 && m <= 16 ) {
        if(n == m ) {
            bool fl = 1 ;
            for(int i = 1 ;i <= n ;i ++) fl &= a[i] == b[i] ;
            if(fl) {cout <<"Yes\n\n" ;}
            else cout <<"No\n\n"; return;
        }
        for(int T = 0 ; T < (1 << n - m) ; T ++ ) {
            list<int> now ;
            for(int i = 1 ;i <= n ;i ++ ) now.push_back(a[i]) ;
            for(int i = 1 ; i <= n - m ; i ++ ) {
                if(T >> (i - 1) & 1) {
                    // 
                    int u = now.front() ; 
                    now.pop_front() ; 
                    int v = now.front() ; 
                    now.pop_front() ; 
                    now.push_back(u ^ v) ;
                }else{
                    int u = now.back() ; 
                    now.pop_back() ; 
                    int v = now.back() ; 
                    now.pop_back() ; 
                    now.push_front(u ^ v) ;
                }
            }
            bool fl = 1 ;
            for(int i = m ; i ; i -- ) {
                if(now.back() == b[i]) {}
                else fl = 0 ;
                now.pop_back();
            }
            if(fl) {
                cout << "Yes\n" ;
                for(int i = 1 ;i <= n - m ; i++  ){
                    if(T >> (i - 1) & 1) cout << 1 << ' ' ;
                    else cout << 2 << ' ' ;
                }cout << '\n' ;
                return ;
            }
        }cout<<"No\n";
    }else if(m == 1){
        int s = 0 ;
        for(int i = 1 ; i <= n ;i ++ ) s ^= a[i] ;
        if(s == b[1]) {
            cout << "Yes\n" ;
            for(int i = 1 ;i <= n - m ; i ++ ) cout << 1 ;
            cout << '\n' ;
        }else cout <<"No\n" ;
    }
}
int main() {
    freopen("night.in","r",stdin) ;
    freopen("night.out","w",stdout) ;
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0) ;
    int c , t ;
    cin >>c >> t ;
    while( t -- ) solve() ;
    return 0 ;
}
// 64 + 30 + 12 = 106