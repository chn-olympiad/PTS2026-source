#include <bits/stdc++.h>

using i64 = long long;

namespace Subtask0 {
    void solve() {
        int t;
        std::cin >> t;

        while (t--) {
            int n, m;
            std::cin >> n >> m;

            std::vector<int> a(n), b(m);
            for (int i = 0; i < n; i++) std::cin >> a[i];
            for (int i = 0; i < m; i++) std::cin >> b[i];

            bool flag = false;
            for (int i = 0; i < (1 << n - m); i++) {
                auto ca = a;
                for (int j = 0; j < n - m; j++) {
                    if (~i >> j & 1) {
                        int v = ca[0] ^ ca[1];
                        ca.erase(ca.begin());
                        ca.erase(ca.begin());
                        ca.push_back(v);
                    } else {
                        int v = ca.back() ^ ca[ca.size() - 2];
                        ca.pop_back();
                        ca.pop_back();
                        ca.insert(ca.begin(), v);
                    }
                }
                if (ca == b) {
                    flag = true;
                    std::cout << "Yes\n";
                    for (int j = 0; j < n - m; j++) {
                        std::cout << (i >> j & 1) + 1 << " ";
                    }
                    std::cout << "\n";
                    break;
                }
            }
            if (!flag) {
                std::cout << "No\n";
            }
        }
    }
}

namespace Subtask1 {
    void solve() {
        int t;
        std::cin >> t;

        while (t--) {
            int n, m;
            std::cin >> n >> m;

            std::vector<int> a(n), b(m);
            int sum = 0;
            for (int i = 0; i < n; i++) { 
                std::cin >> a[i];
                sum ^= a[i];
            }
            for (int i = 0; i < m; i++) std::cin >> b[i];

            if (sum != b[0]) {
                std::cout << "No\n";
            } else {
                std::cout << "Yes\n";
                for (int i = 0; i < n - m; i++) std::cout << 1 << " ";
                std::cout << "\n"; 
            }
        }
    }
}

namespace Subtask2 {
    void solve() {
        int t;
        std::cin >> t;

        while (t--) {
            int n, m;
            std::cin >> n >> m;

            std::vector<int> a(n), b(m);
            for (int i = 0; i < n; i++) std::cin >> a[i];
            for (int i = 0; i < m; i++) std::cin >> b[i];

            int f = -1;
            for (int i = 0; i < m; i++) if (a[i] != b[i]) {
                f = i;
                break;
            }
            int i = f, j = f;
            int sum = 0, c = 0;
            for (; j < m && i < n; ) {
                while (i < n) {
                    sum ^= a[i];
                    i++; c++;
                    if (sum == b[j] && c >= 4 && c % 3 == 1) {
                        c = 0;
                        sum = 0;
                        j++;
                        break;
                    } 
                }
            }  
            if (j != m) {
                std::cout << "No\n";
            } else {
                for (int k = i; k < n; k++) sum ^= a[k];
                if (sum == 0 && (n - i) % 3 == 0) {
                    std::cout << "Yes\n";
                    for (int i = 0; i < n - m; i++) std::cout << 1 << " ";
                    std::cout << "\n"; 
                } else {
                    std::cout << "No\n";
                }
            }
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    int c;
    std::cin >> c;

    if (1 <= c && c <= 2) Subtask0::solve();
    else if (c == 3) Subtask1::solve();
    else if (7 <= c && c <= 11) Subtask2::solve();

    return 0;
}