#include <bits/stdc++.h>
#define int long long
using namespace std;
inline int read() {
    int f = 1, x = 0; char ch = getchar();
    while (!isdigit(ch)) { if (ch == '-') f = -1; ch = getchar(); }
    while (isdigit(ch)) x = x * 10 + ch - '0', ch = getchar();
    return f * x;
}
int c, T, n, k, a[222], b[24444];
int ep(int m) {
    int u = min(n - 1, m);
    return (m + 1) * u - u * (u + 1) / 2;
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    c = read(), T = read();
    while (T--) {
        n = read(), k = read();
        string str;
        cin >> str;
        for (int i = 1;i <= n;i++) a[i] = str[i - 1] - '0';
        /*int ccc = 0;
        for (int l = 1;l <= n;l++) {
            int uuu = 0;
            for (int r = l;r <= n;r++) {
                if (a[r] > a[r - l + 1] && uuu == 0) break;
                if (a[r] < a[r - l + 1]) uuu = 1;
                if (uuu || r - l + 1 < n) ccc++, cout << l << " " << r << "\n";
            }
        }cout << ccc << "\n";
        continue;*/
        if (c >= 1 && c <= 3) {
            int flg = 0;
            for (int y = n;y <= n + 15;y++) {
                if (flg) break;
                int top = (1 << y);
                for (int o = 0;o < top;o++) {
                    if (flg) break;
                    int t = o;
                    for (int i = 1;i <= y;i++)
                        b[i] = t & 1, t >>= 1;
                    //for (int i = 1;i <= y;i++) cout << b[i];
                    //cout << "\n";
                    int chk = 0;
                    for (int i = 1;i + n - 1 <= y;i++) {
                        int yyy = 1;
                        for (int u = i;u <= i + n - 1;u++) yyy &= (b[u] == a[u - i + 1]);
                        chk |= yyy;
                    }
                    if (chk == 0) continue;
                    int cnt = 0;
                    for (int l = 1;l <= y;l++) {
                        int uuu = 0;
                        for (int r = l;r <= y;r++) {
                            if (b[r] > a[r - l + 1] && uuu == 0) break;
                            if (b[r] < a[r - l + 1]) uuu = 1;
                            if (uuu || r - l + 1 < n) cnt++;
                        }
                    }
                    //cout << "cnt : " << cnt << "\n";
                    if (cnt == k) {
                        flg = 1;
                        for (int i = 1;i <= y;i++) cout << b[i];
                        cout << "\n";
                        break;
                    }
                }
            }
            if (!flg) cout << "Impossible\n";
        } else if (c == 4 || c == 5 || c == 6) {
            if (n * (n - 1) / 2 + n - 1 > k) cout << "Impossible\n";
            else {
                int p = k, cnt = 0;
                while (p) {
                    int l = 1, r = 1e8, s = 0;
                    while (l <= r) {
                        int m = (l + r) / 2;
                        int u = ep(m);
                        if (u <= p) s = m, l = m + 1;
                        else r = m - 1;
                    }
                    if (cnt) cout << 1;
                    cnt++;
                    for (int i = 1;i <= s;i++) cout << "0";
                    p -= ep(s);
                    //cout <<s << " " << p << " " << ep(s) << "\n";
                }
                cout << "\n";
            }
        } else {
            if (n * (n - 1) / 2 + n - 1 > k) cout << "Impossible\n";
            else cout << str << "\n";
        }

        //}
    }
    return 0;
}
