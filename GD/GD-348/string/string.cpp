#include <bits/stdc++.h>
#define int long long
using namespace std;
bool flag = 0;
int cnt[205];
string s;
int k;

void dfs(string ans, int len, int x) {
    if (flag) return;
    if (x == len + 1) {
        int res = 0, lst = 0, flg = 0;
        for (int i = 0; i < len; i++) {
            int pos = 0;
            for (int j = i; j < len; j++, pos++) {
                if (ans[j] < s[pos]) {
                    res += len - j;
                    break;
                } else if (ans[j] > s[pos]) {
                    break;
                } else {
                    if (pos == s.size() - 1) {
                        flg = 1;
                        break;
                    }
                    res++;
                }
            }
            if (pos == s.size()) {
                flg = 1;
            }
        }
        // cout << ans << ' ' << res << '\n';
        if (flg && res == k) {
            cout << ans << '\n';
            flag = 1;
        }
        return;
    }
    dfs(ans + '0', len, x + 1);
    dfs(ans + '1', len, x + 1);
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);

    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    
    for (int i = 1; i <= 200; i++) cnt[i] = (i + 1) * i / 2;
    int c, T;
    cin >> c >> T;
    while (T--) {
        int n;
        cin >> n >> k;
        cin >> s;
        flag = 0;
        if (c >= 4 && c <= 6) {
            int now = (n + 2) * (n - 1) / 2;
            if (now > k) {
                cout << "Impossible\n";
                continue;
            }
            if (n == 1 && k > 0) {
                cout << "Impossible\n";
                continue;
            } else if (n == 1 && k == 0) {
                cout << "Impossible\n";
                continue;
            }
            string ans1 = s, ans2 = s;
            int add0 = (k - now) / (n - 1), lft = (k - now) % (n - 1), lft2 = lft + n - 1;
            for (int i = 1; i < add0; i++) ans1 += '0', ans2 += '0';
            if (add0) ans1 += '0';
            while (lft) {
                int pos = upper_bound(cnt + 1, cnt + 201, lft) - cnt - 1;
                ans1 += '1';
                for (int i = 1; i <= pos; i++) ans1 += '0';
                lft -= cnt[pos];
            }
            while (lft2) {
                int pos = upper_bound(cnt + 1, cnt + 201, lft2) - cnt - 1;
                ans2 += '1';
                for (int i = 1; i <= pos; i++) ans2 += '0';
                lft2 -= cnt[pos];
            }
            if (ans1.size() > ans2.size()) swap(ans1, ans2);
            cout << ans1 << '\n';
            continue;
        }
        for (int i = n; i <= 350; i++) {
            dfs("", i, 1);
            if (flag) goto end;
        }
        cout << "Impossible\n";
        end:;
    }
    return 0;
}