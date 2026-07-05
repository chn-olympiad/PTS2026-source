#include <bits/stdc++.h>
#define int long long
using namespace std;
constexpr int MAXN = 255;
int a[MAXN], b[MAXN];
int n, m;
bool flag = 0;

void dfs(int x, string ans) {
    if (flag) return;
    if (x == n - m + 1) {
        deque<int> dq;
        for (int i = 1; i <= n; i++) {
            dq.push_back(a[i]);
        }
        for (char c : ans) {
            if (c == '1') {
                int x = dq.front();
                dq.pop_front();
                int y = dq.front();
                dq.pop_front();
                dq.push_back(x ^ y);
            } else {
                int x = dq.back();
                dq.pop_back();
                int y = dq.back();
                dq.pop_back();
                dq.push_front(x ^ y);
            }
        }
        for (int i = 1; i <= m; i++) {
            if (dq.front() != b[i]) {
                return;
            }
            dq.pop_front();
        }
        flag = 1;
        cout << "Yes\n";
        for (char c : ans) {
            cout << c << ' ';
        }
        cout << '\n';
        return;
    }
    dfs(x + 1, ans + '1');
    dfs(x + 1, ans + '2');
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);

    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    int c, T;
    cin >> c >> T;
    while (T--) {
        flag = 0;
        cin >> n >> m;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }
        for (int i = 1; i <= m; i++) {
            cin >> b[i];
        }
        if (n <= 25) dfs(1, "");
        if (!flag) cout << "No\n";
    }
    return 0;
}