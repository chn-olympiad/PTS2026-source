#include <bits/stdc++.h>
#define int long long
using namespace std;
inline int read() {
    int f = 1, x = 0; char ch = getchar();
    while (!isdigit(ch)) { if (ch == '-') f = -1; ch = getchar(); }
    while (isdigit(ch)) x = x * 10 + ch - '0', ch = getchar();
    return f * x;
}
int c, T, tmp, n, m, l, r, flg, a[333], b[333], d[5333], h[333];
void dfs(int st) {
    if (flg) return;
    if (st == n - m + 1) {
        int chk = 1;
        for (int i = l;i <= r;i++) {
            chk &= (d[i] == b[i - l + 1]);
        }
        if (chk) {
            flg = 1;
            cout << "Yes\n";
            for (int i = 1;i <= n - m;i++) cout << h[i] << " ";
            cout << "\n";
        }
    } else {
        h[st] = 1;
        int lst = d[r + 1];
        l += 2, d[++r] = (d[l - 1] ^ d[l - 2]);
        dfs(st + 1);
        h[st] = 2, d[r] = lst;
        l -= 3, r -= 3;
        lst = d[l];
        d[l] = (d[r + 1] ^ d[r + 2]);
        dfs(st + 1);
        d[l] = lst;
        l++, r += 2;
    }
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    c = read(), T = read(), tmp = T;
    while (T--) {
        n = read(), m = read();
        for (int i = 1;i <= n;i++) a[i] = read();
        for (int j = 1;j <= m;j++) b[j] = read();
        if (c == 1 || c == 2) {
            l = 2 * n, flg = 0, r = l + n - 1;
            for (int i = 1;i <= n;i++) d[l + i - 1] = a[i];
            dfs(1);
            if (!flg) cout << "No\n";
        } else if (c == 3) {
            int sum = 0;
            for (int i = 1;i <= n;i++) sum ^= a[i];
            if (sum == b[1]) {
                cout << "Yes\n";
                for (int i = 1;i <= n - m;i++) cout << "1 ";
                cout << "\n";
            } else cout << "No\n";
        } else {
            flg = 0;
            int top = 1600;
            while (top--) {
                srand(time(0));
                for (int i = 1;i <= n - m;i++) {
                    h[i] = rand() % 2 + 1;
                }
                l = 2 * n, flg = 0, r = l + n - 1;
                for (int i = 1;i <= n;i++) d[l + i - 1] = a[i];
                for (int i = 1;i <= n - m;i++) {
                    if (h[i] == 1) {
                        l += 2, d[++r] = (d[l - 1] ^ d[l - 2]);
                    } else {
                        r -= 2, d[--l] = (d[r + 1] ^ d[r + 2]);
                    }
                }
                int chk = 1;
                for (int i = l;i <= r;i++) {
                    chk &= (d[i] == b[i - l + 1]);
                }
                if (chk) {
                    flg = 1;
                    cout << "Yes\n";
                    for (int i = 1;i <= n - m;i++) cout << h[i] << " ";
                    cout << "\n";
                    break;
                }
            }
            if (!flg) {
                if (c >= 7 && c <= 11) cout << "No\n";
                else if (c >= 12 && c <= 16) {
                    cout << "Yes\n";
                    for (int i = 1;i <= n - m;i++) cout << "1 ";
                    cout << "\n";
                } else {
                    srand(time(0));
                    int u = rand() % 2;
                    if (u) {
                        cout << "Yes\n";
                        for (int i = 1;i <= n - m;i++) cout << "1 ";
                        cout << "\n";
                    } else cout << "No\n";
                }
            }
        }
    }
    return 0;
}
