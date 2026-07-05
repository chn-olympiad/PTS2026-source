#include <bits/stdc++.h>
constexpr int N = 250;
int n, m, c, T, a[N], b[N];
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cin >> c >> T;
    while(T--) {
        std::cin >> n >> m;
        for(int i = 0; i < n; i++) std::cin >> a[i];
        for(int i = 0; i < m; i++) std::cin >> b[i];
        int _tmp = 0;
        for(int i = 0; i < n; i++) _tmp ^= a[i];
        for(int i = 0; i < m; i++) _tmp ^= b[i];
        if(_tmp) {
            std::cout << "No\n"; continue;
        }
        if(m == 1) {
            std::cout << "Yes\n";
            for(int i = 0; i < n - m; i++) std::cout << "1 ";
            std::cout << "\n";
            continue;
        }
        if(n == m) {
            bool test = 1;
            for(int i = 0; i < n; i++) {
                if(a[i] != b[i]) test = 0;
            }
            if(test) {
                std::cout << "Yes\n\n";
            } else {
                std::cout << "No\n";
            }
            continue;
        }
        std::cout << "No\n";
    }
    return 0;
}
