#include <bits/stdc++.h>

using namespace std;

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int cid, tt;
    cin >> cid >> tt;
    while (tt--) {
        int n, k;
        string s;
        cin >> n >> k >> s;
        if (cid <= 3) {
            for (int len = 1; len <= 15; len++)
                for (int st = 0; st < 1 << len; st++) {
                    string t;
                    for (int i = 0; i < len; i++)
                        t += ((st >> i & 1) + 48);
                    if (t.find(s) == string::npos) continue;
                    int cnt = 0;
                    for (int i = 0; i < len; i++)
                        for (int j = 1; i + j - 1 < len; j++)
                            cnt += t.substr(i, j) < s;
                    if (cnt == k) {
                        cout << t << "\n";
                        goto qwq;
                    }
                }
            cout << "Impossible\n";
            qwq:;
        } else if (cid <= 6) {
            int a = 2 * k + (n - 2) * (n - 1);
            int b = 2 * n - 2;
            int len = (a - 1) / b + 1;
            if (a % b) cout << "Impossible\n";
            else cout << string(a / b, '0') << "\n";
        } else cout << "Impossible\n";
    }
    return 0;
}