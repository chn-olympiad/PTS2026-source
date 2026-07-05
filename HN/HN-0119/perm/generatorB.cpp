#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int c = 11, t = 10;
    cout << c << ' ' << t << '\n';
    while (t--) {
        int n = 1000;
        cout << n << '\n';
        vector<int> p;
        for (int i = 0; i < n; ++i) p.push_back(i);
        int Lst = n;
        for (int i = 1; i <= n; ++i) {
            int now = rand() % Lst;
            cout << now << ' ';
            p.erase(p.begin() + now, p.begin() + now + 1);
            Lst = now;
            if (!now) break;
        }
        for (int i : p) cout << i << ' ';
        cout << '\n';
    }
}