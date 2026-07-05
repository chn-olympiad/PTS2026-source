#include <bits/stdc++.h>
using namespace std;
int C, T, n, m, a[255], b[255];
void solve() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) cin >> b[i];
    if(C <= 2) {
        for(int i = 0; i < (1 << n - m); i++) {
            deque<int> c;
            for(int j = 1; j <= n; j++) c.push_back(a[j]);
            for(int j = 0; j < (n - m); j++) {
                if((i >> j) & 1) {
                    int x = c.front();
                    c.pop_front();
                    int y = c.front();
                    c.pop_front();
                    c.push_back(x ^ y);
                } else {
                    int x = c.back();
                    c.pop_back();
                    int y = c.back();
                    c.pop_back();
                    c.push_front(x ^ y);
                }
            }
            int flg = 1;
            for(int j = 1; j <= m; j++) {
                if(c.front() != b[j]) flg = 0;
                c.pop_front();
            }
            if(flg) {
                cout << "Yes\n";
                for(int j = 0; j < (n - m); j++) {
                    if((i >> j) & 1) cout << "1 ";
                    else cout << "2 ";
                }
                cout << "\n";
                return;
            }
        }
        cout << "No\n";
        return;
    }
    if(C == 3) {
        for(int i = 2; i <= n; i++) a[1] ^= a[i];
        if(a[1] == b[1]) {
            cout << "Yes\n";
            for(int i = 1; i < n; i++) cout << "1 ";
            cout << "\n";
        } else cout << "No\n";
        return;
    }
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> C >> T;
    while(T--) solve();
    return 0;
}

