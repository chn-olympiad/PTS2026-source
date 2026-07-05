#include <bits/stdc++.h>
using namespace std;

void sol() {
    int n, m; cin >> n >> m;
    vector<int> a(n + 1), b(m + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= m; ++i) cin >> b[i];
    if (n == m) {
        bool vaild = true;
        for (int i = 1; i <= n; ++i) if (a[i] != b[i]) {
            vaild = false;
            break;
        }
        cout << (vaild ? "Yes\n\n" : "No\n");
        return;
    }
    for (int i = 0; i < (1 << (n - m)); ++i) {
        //0:L,1:R;
        deque<int> dq;
        for (int j = 1; j <= n; ++j) dq.push_back(a[j]);
        for (int j = 0; j < n - m; ++j) {
            if ((i >> j)&1) dq.push_front(dq[dq.size()-1] ^ dq[dq.size()-2]), dq.pop_back(), dq.pop_back();
            else dq.push_back(dq[0] ^ dq[1]), dq.pop_front(), dq.pop_front();
        }
        bool vaild = true;
        for (int i = 1; i <= m; ++i) if (dq[i-1] != b[i]) {
            vaild = false;
            break;
        }
        if (vaild) {
            cout << "Yes\n";
            for (int j = 0; j < n - m; ++j) cout << (((i >> j) & 1) + 1) << " \n"[j == n - m - 1];
            return;
        } else continue;
    }
    cout << "No\n";
}
void test3() {
    int n, m; cin >> n >> m;
    vector<int> a(n + 1), b(m + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= m; ++i) cin >> b[i];
    for (int i = 1; i <= n; ++i) a[i] ^= a[i-1];
    if (a[n] == b[1]) {
        cout << "Yes\n";
        for (int i = 0; i < n-1; ++i) cout << 1 << ' ';
        cout << '\n';
    } else cout << "No\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, t; cin >> c >> t;
    while (t--) {
        if (c == 3) test3();
        else sol();
    }
    return 0;
}