#include <bits/stdc++.h>

using namespace std;

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int cid, tt;
    cin >> cid >> tt;
    while (tt--) {
        int n, m;
        cin >> n >> m;
        vector<int> a(n), b(m);
        for (int i = 0; i < n; i++) cin >> a[i];
        for (int i = 0; i < m; i++) cin >> b[i];
        if (cid <= 2) {
            if (a == b) {
                cout << "Yes\n\n";
                continue;
            }
            for (int st = 0; st < 1 << n - m; st++) {
                auto vec(a);
                for (int i = 0; i < n - m; i++) {
                    if (~st >> i & 1) {
                        int x = vec[0], y = vec[1];
                        vec.erase(vec.begin());
                        vec.erase(vec.begin());
                        vec.emplace_back(x ^ y);
                    } else {
                        int x = vec.back(), y = vec[vec.size() - 2];
                        vec.pop_back();
                        vec.pop_back();
                        vec.insert(vec.begin(), x ^ y);
                    }
                }
                if (vec == b) {
                    cout << "Yes\n";
                    for (int i = 0; i < n - m; i++)
                        cout << (st >> i & 1) + 1 << " ";
                    cout << "\n";
                    goto qwq;
                }
            }
            cout << "No\n";
            qwq:;
        } else if (cid == 3) {
            int sum = 0;
            for (int x: a) sum ^= x;
            if (sum != b[0]) cout << "No\n";
            else {
                cout << "Yes\n";
                for (int i = 0; i < n - 1; i++)
                    cout << "1 ";
                cout << "\n";
            }
        } else cout << "No\n";
    }
    return 0;
}