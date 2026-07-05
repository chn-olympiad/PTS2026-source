#include <bits/stdc++.h>
#define int long long
#define IOS ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)
using namespace std;
int cid, T, n, k;
const string genshin = "MAN! What can I say? MY NEFER OUT. ";
string s;
namespace A {
    int check(string s) {
        int cnt = 0;
        for (int i = 0; i < s.size(); i++) {
            string t = "";
            for (int j = i; j < s.size(); j++) {
                t += s[j];
                if (t < ::s)
                    cnt++;
            }
        }
        return cnt;
    }
    bool check2(string s) {
        if (s.size() < ::s.size())
            return false;
        for (int i = 0; i <= s.size() - ::s.size(); i++)
            if (s.substr(i, ::s.size()) == ::s)
                return true;
        return false;
    }
    void work() {
        if (check(s) > k) {
            cout << "Impossible\n";
            return;
        }
        string ans = genshin;
        for (int i = 0; i < 1 << 15; i++)
            for (int j = 0; j < 15; j++) {
                string str = "";
                for (int k = j; ~k; k--)
                    str += '0' + (i >> k & 1);
                if (!check2(str))
                    continue;
                if (check(str) == k and str.size() < ans.size())
                    ans = str;
            }
        if (ans == genshin)
            ans = "Impossible";
        cout << ans << "\n";
    }
}
namespace B {
    void work() {
        k -= n * (n + 1) / 2 - 1;
        if (k < 0) {
            cout << "Impossible\n";
            return;
        }
        string pre = "", ans = genshin;
        while (k >= n - 1) {
            k -= n - 1;
            pre += '0';
            int tmp = k;
            string suf = "";
            if (tmp) {
                int cnt = n;
                while (tmp) {
                    if (cnt == n or tmp < cnt + 1) {
                        suf += '1';
                        cnt = 0;
                    }
                    suf += '0';
                    tmp -= cnt + 1;
                    cnt++;
                }
            }
            if (ans == genshin or (pre + s + suf).size() < ans.size())
                ans = pre + s + suf;
        }

        cout << ans << "\n";
    }
}
namespace C {
    void work() {
        for (int len = 1; len <= 2000; len++) {
            for (int x = 1; x <= len; x++) {
                int y = len - x;
                if (x * (x + 1) / 2 + y * (y + 1) / 2 + x * (n + y) + y * (n - 1) == k - (n * (n + 1) / 2 - 1)) {
                    for (int i = 1; i <= x; i++)
                        cout << 0;
                    cout << s;
                    for (int i = 1; i <= y; i++)
                        cout << 0;
                    cout << "\n";
                    return;
                }
            }
        }
        cout << "Impossible\n";
    }
}
namespace D {  // wrong
    void work() {
        int c0 = 0;
        for (int i = 0; i < n; i++)
            if (s[i] == '0')
                c0++;
        k -= c0 * (c0 + 1) / 2 + n - c0 - 1;
        cout << k << "\n";
        string pre = "", ans = genshin;
        int len = n;
        while (len <= 5000) {
            len++;
            pre += '0';
            k -= pre.size() + n;
            if (k < 0)
                break;
            int tmp = k, tlen = len;
            string suf = "";
            if (tmp > 0) {
                int cnt = 0;
                while (tlen <= 5000) {
                    if (tmp <= 0)
                        break;
                    if (cnt == c0 or tmp < cnt + pre.size()) {
                        suf += '1';
                        tmp -= pre.size();
                        cnt = 0;
                    } else {
                        suf += '0';
                        cnt++;
                        tmp -= cnt + pre.size();
                        tlen++;
                    }
                    if (tmp <= 0)
                        break;
                }
            }
            if (tmp == 0 and (ans == genshin or (pre + s + suf).size() < ans.size()))
                ans = pre + s + suf;
        }
        if (ans == genshin)
            ans = "Impossible";
        cout << ans << "\n";
    }
}
void solve() {
    cin >> n >> k >> s;
    if (cid <= 3)
        A::work();
    else if (4 <= cid and cid <= 6)
        B::work();
    else if (7 <= cid and cid <= 9)
        C::work();
    else if (10 <= cid and cid <= 12)
        D::work();
    else
        cout << "Impossible\n";
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    IOS;
    cin >> cid >> T;
    while (T--)
        solve();
    return 0;
}