#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pr pair<int, int>
#define pb push_back
#define mid (l + r) / 2
#define ls num << 1
#define rs num << 1 | 1

inline int read() {
    int x = 0, m = 1;
    char ch = getchar();
    while (!isdigit(ch)) {
        if (ch == '-') m = -1;
        ch = getchar();
    }
    while (isdigit(ch)) {
        x = x * 10 + ch - 48;
        ch = getchar();
    }
    return x * m;
}

inline void write(int x) {
    if (x < 0) {
        putchar('-');
        write(-x);
        return;
    }
    if (x >= 10) write(x / 10);
    putchar(x % 10 + '0');
}

const int N = 255;

int a[N], b[N], c[N], d[N], Max[N], Mx[N], path[N], pth[N], s[N], pos[N], Min[N];
vector<int> ans;

void print() {
    for (auto u : ans) write(u), putchar(' ');
    putchar('\n');
}

void solve() {
    int n = read(), m = read();
    auto chk = [&](int x, int y) -> int {
        if (x & 1) return 0;
        s[0] = 0;
        for (int i = 1; i <= n; i++) s[i] = s[i - 1] ^ c[i];
        for (int i = 1; i <= m; i++) Max[i] = Mx[i] = 0, Min[i] = n + 1;
        Min[0] = 0;
        Max[m + 1] = Mx[m + 1] = path[n + 1] = n + 1;
        pth[m + 1] = m + 1;
        int lst = n + 1;
        for (int j = 1; j <= n && m + 1 - j > 0 && lst - j > x; j++) {
            if (d[m + 1 - j] != c[lst - j]) break;
            if (Max[m + 1 - j] < lst - j) {
                Max[m + 1 - j] = lst - j;
                path[m + 1 - j] = lst;
            }
        }
        for (int i = m; i >= 1; i--) {
            int p = 0;
            for (int j = lst - 4; j > x; j -= 3) {
                if ((s[lst - 1] ^ s[j - 1]) == d[i]) {
                    p = j;
                    break;
                }
            }
            if (!p) break;
            lst = p;
            pos[lst] = i;
            if (Max[i] < p) {
                Max[i] = p;
                path[i] = p;
            }
            for (int j = 1; j <= n && i - j > 0 && lst - j > x; j++) {
                if (d[i - j] != c[lst - j]) break;
                if (Max[i - j] < lst - j) {
                    Max[i - j] = lst - j;
                    path[i - j] = lst;
                }
            }
        }
        for (int i = m; i >= 1; i--) {
            if (Max[i]) {
                if (Mx[i] <= Max[i]) {
                    Mx[i] = Max[i];
                    pth[i] = i;
                }
                int lst = Max[i];
                for (int j = i - 1; j > 0; j--) {
                    int p = 0;
                    for (int l = lst - 4; l > x; l -= 3) {
                        if ((s[lst - 1] ^ s[l - 1]) == d[j]) {
                            p = l;
                            break;
                        }
                    }
                    if (!p) break;
                    lst = p;
                    if (Mx[j] < p) {
                        Mx[j] = p;
                        pth[j] = i;
                    }
                }
            }
        }
        lst = 0;
        for (int i = 1; i <= m; i++) {
            int p = 0;
            for (int j = lst + 2; j <= x; j += 3) {
                if ((s[j] ^ s[lst]) == d[i]) {
                    p = j;
                    break;
                }
            }
            if (!p) break;
            lst = p;
            Min[i] = lst;
        }
        for (int i = 0; i <= m; i++) {
            if (Min[i] < Mx[i + 1]) {
                if (!i && x) continue;
                if (i == m && y) continue;
                lst = 0;
                vector<int> ().swap(ans);
                vector<int> L, R;
                for (int j = 1; j < i; j++) {
                    for (int l = lst + 2; l <= x; l += 3) {
                        if ((s[l] ^ s[lst]) == d[j]) {
                            L.pb(l - lst);
                            lst = l;
                            break;
                        }
                    }
                }
                if (i) L.pb(x - lst);
                int kk = pth[i + 1];
                lst = n + 1;
                for (int j = m; j >= max(path[kk], i + 2); j--) {
                    for (int l = lst - 4; l > x; l -= 3) {
                        if ((s[lst - 1] ^ s[l - 1]) == d[j]) {
                            R.pb(lst - l);
                            lst = l;
                            break;
                        }
                    }
                }
                for (int j = path[kk] - 1; j >= max(kk, i + 2); j--) R.pb(1), lst--;
                for (int j = kk - 1; j > i + 1; j--) {
                    for (int l = lst - 4; l > x; l -= 3) {
                        if ((s[lst - 1] ^ s[l - 1]) == d[j]) {
                            R.pb(lst - l);
                            lst = l;
                            break;
                        }
                    }
                }
                if (i < m) R.pb(lst - x - 1);
                int tot = 0;
                while (!R.empty() && R.back() > 1) {
                    while (R.back() > 4) {
                        ans.pb(1);
                        ans.pb(1);
                        ans.pb(2);
                        R.back() -= 3;
                    }
                    tot++;
                    ans.pb(1);
                    ans.pb(1);
                    R.pop_back();
                }
                while (tot--) ans.pb(2);
                while (!L.empty()) {
                    while (L.back() > 2) {
                        ans.pb(2);
                        ans.pb(2);
                        ans.pb(1);
                        L.back() -= 3;
                    }
                    ans.pb(2);
                    L.pop_back();
                }
                reverse(R.begin(), R.end());
                tot = 0;
                while (!R.empty() && R.back() > 1) {
                    while (R.back() > 4) {
                        ans.pb(2);
                        ans.pb(2);
                        ans.pb(1);
                        R.back() -= 3;
                    }
                    tot++;
                    ans.pb(2);
                    ans.pb(2);
                    R.pop_back();
                }
                while (tot--) ans.pb(1);
                return 1;
            }
        }
        for (int i = 1; i <= m; i++) {
            if (Min[i - 1] < Mx[i + 1]) {
                if ((((Mx[i + 1] - x - 1) - (x - Min[i - 1])) % 3 + 3) % 3 == 1) continue;
                if (Mx[i + 1] - x == 2 && pth[i + 1] != i + 1) continue;
                int lw = x - Min[i - 1], rw = Mx[i + 1] - x - 1;
                lst = 0;
                vector<int> ().swap(ans);
                vector<int> L, R;
                for (int j = 1; j < i; j++) {
                    for (int l = lst + 2; l <= x; l += 3) {
                        if ((s[l] ^ s[lst]) == d[j]) {
                            L.pb(l - lst);
                            lst = l;
                            break;
                        }
                    }
                }
                int kk = pth[i + 1];
                lst = n + 1;
                for (int j = m; j >= path[kk]; j--) {
                    for (int l = lst - 4; l > x; l -= 3) {
                        if ((s[lst - 1] ^ s[l - 1]) == d[j]) {
                            R.pb(lst - l);
                            lst = l;
                            break;
                        }
                    }
                }
                for (int j = path[kk] - 1; j >= kk; j--) R.pb(1), lst--;
                for (int j = kk - 1; j > i; j--) {
                    for (int l = lst - 4; l > x; l -= 3) {
                        if ((s[lst - 1] ^ s[l - 1]) == d[j]) {
                            R.pb(lst - l);
                            lst = l;
                            break;
                        }
                    }
                }
                while (lw > 3) {
                    ans.pb(2);
                    ans.pb(2);
                    ans.pb(1);
                    lw -= 3;
                }
                while (rw > lw + 1) {
                    ans.pb(1);
                    ans.pb(1);
                    ans.pb(2);
                    rw -= 3;
                }
                if (rw == 1) {
                    ans.pb(2);
                    ans.pb(1);
                    ans.pb(2);
                    int tot = 0;
                    while (!L.empty()) {
                        while (L.back() > 2) {
                            ans.pb(2);
                            ans.pb(2);
                            ans.pb(1);
                            L.back() -= 3;
                        }
                        ans.pb(2);
                        L.pop_back();
                    }
                    reverse(R.begin(), R.end());
                    tot = 0;
                    while (!R.empty() && R.back() > 1) {
                        while (R.back() > 4) {
                            ans.pb(2);
                            ans.pb(2);
                            ans.pb(1);
                            R.back() -= 3;
                        }
                        tot++;
                        ans.pb(2);
                        ans.pb(2);
                        R.pop_back();
                    }
                    while (tot--) ans.pb(1);
                    return 1;
                }
                else {
                    while (rw > 2) {
                        ans.pb(1);
                        ans.pb(2);
                        lw--;
                        rw--;
                    }
                    ans.pb(1);
                    int tot = 0;
                    while (!R.empty() && R.back() > 1) {
                        while (R.back() > 4) {
                            ans.pb(1);
                            ans.pb(1);
                            ans.pb(2);
                            R.back() -= 3;
                        }
                        tot++;
                        ans.pb(1);
                        ans.pb(1);
                        R.pop_back();
                    }
                    while (tot--) ans.pb(2);
                    ans.pb(2);
                    while (!L.empty()) {
                        while (L.back() > 2) {
                            ans.pb(2);
                            ans.pb(2);
                            ans.pb(1);
                            L.back() -= 3;
                        }
                        ans.pb(2);
                        L.pop_back();
                    }
                    reverse(R.begin(), R.end());
                    tot = 0;
                    while (!R.empty() && R.back() > 1) {
                        while (R.back() > 4) {
                            ans.pb(2);
                            ans.pb(2);
                            ans.pb(1);
                            R.back() -= 3;
                        }
                        tot++;
                        ans.pb(2);
                        ans.pb(2);
                        R.pop_back();
                    }
                    while (tot--) ans.pb(1);
                    return 1;
                }
            }
        }
        return 0;
    };
    int dududu = 0;
    for (int i = 1; i <= n; i++) dududu ^= (a[i] = c[i] = read());
    for (int i = 1; i <= m; i++) dududu ^= (b[i] = d[i] = read());
    if (dududu) {
        puts("No");
        return;
    }
    for (int i = 1; i <= n; i++) {
        int tmp = c[n];
        for (int j = n; j > 1; j--) c[j] = c[j - 1];
        c[1] = tmp;
        if (chk(i, n - i)) {
            puts("Yes");
            print();
            return;
        }
    }
    for (int i = 1; i <= n; i++) {
        int tmp = c[1];
        for (int j = 1; j < n; j++) c[j] = c[j + 1];
        c[n] = tmp;
        reverse(d + 1, d + m + 1);
        reverse(c + 1, c + n + 1);
        if (chk(i, n - i)) {
            puts("Yes");
            for (int j = 0; j < ans.size(); j++) ans[j] = 3 - ans[j];
            print();
            return;
        }
        reverse(d + 1, d + m + 1);
        reverse(c + 1, c + n + 1);
    }
    puts("No");
}

signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int zysAKIOI = read(), t = read();
    while (t--) solve();
}