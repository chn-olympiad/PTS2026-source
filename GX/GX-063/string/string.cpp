#include<bits/stdc++.h>
using namespace std ;
namespace Task1{
    int c[1000] ;
    void wk() {
        int n , k ;
        string s ;
        cin >> n >> k >> s ;
        for(int len = n ; len <= 15; len ++ ) {
            for(int T = 0 ; T < (1<<len) ; T ++ ) {
                for(int o = 0 ; o < len ; ++ o ) c[o] = T >> o &1 ;
                bool fl = 0 ;
                int sum = 0;
                for(int o = 0 ; o < len ; ++ o ) {
                    bool xy = 0 , dy = 0 ;
                    for(int r = o ; r < len; r ++ ) {
                        if(!xy && !dy) {
                            if(c[r] < s[r-o] - '0' ) xy = 1 ;
                            else if(c[r] > s[r - o] - '0' ) dy = 1 ;
                        }
                        if(r - o == n - 1 && !xy && !dy) {
                            fl = 1 ;
                            break ;
                        }
                        if(!dy) sum ++ ;
                    }
                }
                // for(int i = 0 ; i < len ; i ++ )cout << c[i] ;cout<<'\n'; 
                // cout << fl << ' ' << sum<<'\n';
                if(fl && sum == k ) {
                    for(int i = 0 ; i < len ; i ++ )cout << c[i] ;cout<<'\n'; return ;
                }
            }
        }
        cout <<"Impossible\n" ;
    }
};
namespace Task2{
    const int N = 3005 ;
    int f[N] , cz[N] ; 
    void wk() {
        int n , k ;
        cin >> n >> k ;
        f[0] = 0;
        for(int i = 1 ;i <= k ;i ++) {
            f[i] = 1e9 ;
            for(int j = 1 , now = 1 ; now <= i && j < n ; j ++ , now += j ) {
                if(f[i] > f[i - now] + 1 + j ) f[i] = f[i - now] + 1 + j , cz[i] = j ; 
            }
        }
        string s ;
        cin >> s ;
        if(n == 1){cout <<"Impossible\n";return ;}
        int now = 0 ;
        for(int i = 1 ; i < n ; i ++ ) now += (n - i + 1 ) ;
        if(now > k) {cout << "Impossible\n" ; return ; }
        vector<int> ans ;
        int ch = (k - now) / (n - 1) ;
        int mn = 1e9 ;
        for(int z = 0; z <= ch ; z ++ ) {
            now = 0 ;
            for(int i = 1 ; i < n ; i ++ ) now += (n - i + 1 ) ;
            now += z * (n - 1) ;
            int res = n + z + f[k - now] ;
            if(res < mn ) {
                mn = res ;
                ans.clear() ;
                ans.push_back(n + z) ;
                while(now < k) {
                    int p = cz[k - now] ;
                    now += p * (p + 1)/ 2 ;
                    ans.push_back(p) ;
                }
            }
        }
        for(int i = 0 ; i < ans.size() ; i ++) {
            for(int j = 1 ; j <= ans[i] ; j ++ ) cout << 0 ;
            if(i < ans.size() - 1) cout << 1 ; 
        }
        cout << '\n' ;
    }
};
int main() {
    freopen("string.in","r",stdin) ;
    freopen("string.out","w",stdout) ; 
    ios::sync_with_stdio(0) , cin.tie(0),cout.tie(0) ;
    int c , T;
    cin >> c >> T ;
    while( T -- ) {
        if(c <= 3) Task1::wk() ;
        else if(c <= 6) Task2::wk() ;
    }
    return 0 ; 
}
// 30