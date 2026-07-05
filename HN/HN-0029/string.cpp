#include <bits/stdc++.h>
using std::cin;

namespace solution {
    const int N = 205;
    int n, k;
    std::string S;
    void solve(int c = 0){
        cin >> n >> k >> S;
        if(std::count(S.begin(), S.end(), '0')){
            for(int i = n; ; i++){
                int cnt = 0;
                for(int j = 1; j < n; j++) cnt += i - j + 1;
                std::cerr << cnt << ' ';
                if(cnt == k){
                    for(int j = 0; j < i; j++) std::cout << '0';
                    return std::cout << '\n', void();
                }
                if(cnt > k) return std::cout << "Impossible\n", void();
            }
        }
        for(int m = n; m <= 15; m++){
            for(int  _ = 0; _ < (1 << m); _++){
                std::string T; for(int i = 0; i < m; i++) T += ((_ >> i & 1) + '0');
                if(T.find(S) == std::string::npos) continue;
                int res = 0;
                for(int i = 0; i < m; i++){
                    bool eq = true;
                    for(int j = 0; i + j < m; j++){
                        if(T[i + j] < S[j]) res++, eq = false;
                        else if(!eq) res++;
                        else if(eq && T[i + j] == S[j]){
                            if(j == n - 1) break;
                            res++;
                        }
                        else break;
                    }
                }
                if(res == k) return std::cout << T << '\n', void();
            }
        }
        std::cout << "Impossible\n";
    }
}

signed main(){
    #ifndef LOCAL
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    #endif
    std::ios::sync_with_stdio(false), cin.tie(nullptr);
    int c, T; cin >> c >> T; while(T--) solution::solve(c);
    return 0;
}

// [string.cpp] Think twice, code once.
// Written by xiezheyuan
