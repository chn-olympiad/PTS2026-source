#include <bits/stdc++.h>
using std::cin;

namespace solution {
    int n, m, a[255], b[255];
    void solve(){
        cin >> n >> m;
        for(int i = 1; i <= n; i++) cin >> a[i];
        for(int i = 1; i <= m; i++) cin >> b[i];
        if(m == 1){
            int ans = 0; for(int i = 1; i <= n; i++) ans ^= a[i];
            if(ans == b[1]){
                std::cout << "Yes\n";
                for(int i = 1; i < n; i++) std::cout << 1 << ' ';
                std::cout << '\n';
            }
            else std::cout << "No\n";
            return;
        }
        if(n - m > 20){
            int ans = 0; for(int i = 1; i <= n; i++) ans ^= a[i];
            int ret = 0; for(int i = 1; i <= m; i++) ret ^= b[i];
            if(ans == ret){
                std::cout << "Yes\n";
                for(int i = 1; i <= n - m; i++) std::cout << 1 << ' ';
                std::cout << '\n';
            }
            else std::cout << "No\n";
            return;
        }
        for(int i = 0; i < (1 << (n - m)); i++){
            std::deque<int> Q; for(int j = 1; j <= n; j++) Q.push_back(a[j]);
            for(int j = 0; j < n - m; j++){
                if((i >> j) & 1){
                    int u = Q.back(); Q.pop_back();
                    int v = Q.back(); Q.pop_back();
                    Q.push_front(u ^ v);
                }
                else{
                    int u = Q.front(); Q.pop_front();
                    int v = Q.front(); Q.pop_front();
                    Q.push_back(u ^ v);
                }
            }
            std::vector<int> v(m + 1);
            for(int j = 1; j <= m; j++) v[j] = Q.front(), Q.pop_front();
            if(std::equal(b + 1, b + m + 1, v.begin() + 1)){
                std::cout << "Yes\n";
                for(int j = 0; j < n - m; j++) std::cout << ((i >> j) & 1 ? 2 : 1) << ' ';
                std::cout << '\n';
                return ;
            }
        }
        std::cout << "No\n";
    }
}

signed main(){
    #ifndef LOCAL
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    #endif
    std::ios::sync_with_stdio(false), cin.tie(nullptr);
    int c, T; cin >> c >> T; while(T--) solution::solve();
    return 0;
}

// [night.cpp] Think twice, code once.
// Written by xiezheyuan
