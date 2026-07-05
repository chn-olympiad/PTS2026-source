#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    srand(time(nullptr));
    
    freopen("perm.in", "w", stdout);

    int c = 9, t = 10;
    cout << c << ' ' << t << '\n';
    while (t--) {
        int n = 1000 - rand() % 100;
        cout << n << '\n';
        cout << 0 << ' ';
        --n;
        vector<int> perm;
        for (int i = 1; i <= n; ++i) perm.push_back(i);
        for (int i = 1; i <= n; ++i) {
            int pos = rand() % perm.size();
            cout << perm[pos] << ' ';
            perm.erase(perm.begin() + pos, perm.begin() + pos + 1);
        }
        cout << '\n';
    }
}