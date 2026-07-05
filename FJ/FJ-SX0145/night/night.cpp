#include <bits/stdc++.h>
using namespace std;
const int N = 305;
int a[N], b[N];
inline void solve1() {
    int n, m; cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    if (n == m) {
        for (int i = 1; i <= n; i++)
            if (a[i] ^ b[i]) return cout << "No\n", void();
        cout << "Yes\n\n"; return;
    }
    int s = n - m;
    for (int i = 0; i < (1 << s); i++) {
        deque <int> q;
        for (int i = 1; i <= n; i++) q.push_back(a[i]);
        for (int j = 0; j < s; j++) {
            if (i >> j & 1) {
                int t = q.back(); q.pop_back();
                q.push_front(t ^ q.back()), q.pop_back();
            } else {
                int t = q.front(); q.pop_front();
                q.push_back(t ^ q.front()), q.pop_front();
            }
        }
        bool fl = 1;
        for (int j = 1; j <= m; j++) 
            fl &= b[j] == q[j - 1];
        if (fl) {
            cout << "Yes\n";
            for (int j = 0; j < s; j++)
                cout << (i >> j & 1) + 1 << ' ';
            cout << '\n'; return; 
        }
    }
    cout << "No\n"; 
}
inline void solve2() {
    int n, m, s = 0; cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> a[i], s ^= a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    if (s ^ b[1]) return cout << "No\n", void();
    cout << "Yes\n"; 
    for (int i = 1; i <= n - m; i++) cout << "1 ";
    cout << '\n'; 
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout); 
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int c, T; cin >> c >> T;
    while (T--) {
        if (c <= 2) solve1();
        else solve2();
    }
    return 0; 
}