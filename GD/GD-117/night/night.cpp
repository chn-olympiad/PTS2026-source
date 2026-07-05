#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int n, m, a[N], b[N];
int sum[N];
using pii = pair<int, int>;
void solve1() {
    if (sum[n] == b[1]) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) cout << 1 << ' ';
        cout << '\n';
    } else cout << "No\n";
}
void solve2() {
    int sumb = 0;
    for (int i = 1; i <= m; i++) sumb ^= b[i];
    if (sumb == sum[n]) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) cout << 1 << ' ';
        cout << '\n';
    } else cout << "No\n";
}
void solve3() {
    for (int c = 0; c < (1 << n - m); c++) {
        deque<int> qa;
        for (int i = 1; i <= n; i++) qa.push_back(a[i]);
        for (int i = 0; i < n - m; i++)
            if (!(c >> i & 1)) {
                int x = qa.front(); qa.pop_front();
                int y = qa.front(); qa.pop_front();
                qa.push_back(x ^ y);
            } else {
                int x = qa.back(); qa.pop_back();
                int y = qa.back(); qa.pop_back();
                qa.push_front(x ^ y);
            }
        bool fl = 1;
        for (int i = 1; i <= m; i++) fl &= qa[i - 1] == b[i];
        if (fl) {
            cout << "Yes\n";
            for (int i = 0; i < n - m; i++)
                cout << (c >> i & 1) + 1 << ' ';
            cout << '\n';
            return;
        }
    }
    return void(cout << "No\n");
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);
    int c, T;
    for (cin >> c >> T; T; T--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= n; i++) sum[i] = sum[i - 1] ^ a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        if (c == 3) solve1();
        else if (n <= 16) solve3();
        else if (m == 2) solve2();
    }
    return 0;
}
