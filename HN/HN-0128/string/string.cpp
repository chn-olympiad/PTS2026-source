#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 310, M = 3010;

int c, T, n, k;
string s, ans;

void dfs(int t, int len, string str) {
    if (!ans.empty()) return ;
    if (t == len + 1) {
        bool flag = 0;
        for (int i = 0; i < len; i++) {
            bool now = 1;
            for (int j = 1; j <= n; j++) {
                now &= s[j] == str[i + j - 1];
            }
            flag |= now;
        }
        int cnt = 0;
        for (int i = 0; i < len; i++) {
            int j = 1;
            for (; j <= n && i + j - 1 <= len && s[j] == str[i + j - 1]; j++);
            if (j == n + 1) cnt += n - 1;
            else if (j == len - i + 1) cnt += j - 1;
            else cnt += s[j] > str[i + j - 1] ? len - i : j - 1;
        }
        flag &= cnt == k;
        if (flag) ans = str;
        return ;
    }
    dfs(t + 1, len, str + '0');
    dfs(t + 1, len, str + '1');
}

void Solve() {
    cin >> n >> k >> s, s = ' ' + s;
    if (c <= 3) {
        ans.clear();
        for (int i = n; i <= 15; i++) {
            dfs(1, i, "");
        }
        cout << (ans.empty() ? "Impossible" : ans) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c >> T;
    while (T--) Solve();
    return 0;
}