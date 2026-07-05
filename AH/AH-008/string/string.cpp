#include <bits/stdc++.h>

using namespace std;

#define ll long long

const int N = 205;

int c, T, d, flag, n, k;
char s[2005], t[2005];
int f[4005], g[4005], a[4005], b[4005];

int check(int l, int r) {
    int ans = 0;
    for (int i = l; i <= r; i++) {
        for (int j = i; j <= r; j++) {
            if (s[j] < t[j - i]) {
                ans += r - j + 1;
                break;
            } else if (s[j] > t[j - i]) {
                break;
            } else {
                if (j - i + 1 < n) ans++;
            }
        }
    }
    return ans;
}

void dfs(int l, int r) {
    int res = check(l, r);
    if (res > k) return;
    if (res == k) {
        flag = 1;
        for (int i = l; i <= r; i++) putchar(s[i]);
        putchar('\n');
        return;
    }
    if (r - l + 1 != d) {
        s[l - 1] = '0';
        dfs(l - 1, r);
        if (flag) return;
        s[l - 1] = '1';
        dfs(l - 1, r);
        if (flag) return;
        s[r + 1] = '1';
        dfs(l, r + 1);
        if (flag) return;
        s[r + 1] = '0';
        dfs(l, r + 1);
    }
}

void speci() {
    string s(n, 0);
    int now = n * (n + 1) / 2 - 1;
    if (n == 1) {
        if (k > 0) {cout << "Impossible\n"; return;}
        else {cout << s << "\n"; return;}
    }
    if (k < now) {cout << "Impossible\n"; return;}
    else if (k == now) {cout << s << "\n"; return;}
    k -= now;
    a[n] = n - 1, b[n] = 1;
    for (int i = 1; i < n; i++) {
        a[i] = i * (i + 1) / 2;
        b[i] = i;
    }
    memset(f, 0x3f, sizeof(f));
    f[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = a[i]; j <= k; j++) {
            if (f[j] > f[j - a[i]] + b[i]) {
                g[j] = i;
                f[j] = f[j - a[i]] + b[i];
            }
        }
    }
    now = k;
    while (now) {
        int p = g[now];
        now -= a[p];
        string add(p, '0');
        if (p == n) s += "0";
        else s += "1" + add;
    }
    cout << s << "\n";
}

void work1() {
    while (T--) {
        scanf("%d%d", &n, &k);
        flag = 0;
        scanf("%s", s + 100);
        bool ff = 1;
        for (int i = 0; i < n; i++) {
            t[i] = s[i + 100];
            if (t[i] == '1') ff = 0;
        }
        if (ff) {
            memcpy(s, t, sizeof(s));
            speci();
            continue;
        }
        t[n] = '\0';
        for (d = n; !flag && d <= n + 10; d++) {
            dfs(100, 100 + n - 1);
        }
        if (!flag) printf("Impossible\n");
    }
}

void work2() {
    // ios::sync_with_stdio(0);
    // cin.tie(0), cout.tie(0);
    while (T--) {
        cin >> n >> k;
        string s;
        cin >> s;
        int now = n * (n + 1) / 2 - 1;
        if (n == 1) {
            if (k > 0) {cout << "Impossible\n"; continue;}
            else {cout << s << "\n"; continue;}
        }
        if (k < now) {cout << "Impossible\n"; continue;}
        else if (k == now) {cout << s << "\n"; continue;}
        k -= now;
        a[n] = n - 1, b[n] = 1;
        for (int i = 1; i < n; i++) {
            a[i] = i * (i + 1) / 2;
            b[i] = i;
        }
        memset(f, 0x3f, sizeof(f));
        f[0] = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = a[i]; j <= k; j++) {
                if (f[j] > f[j - a[i]] + b[i]) {
                    g[j] = i;
                    f[j] = f[j - a[i]] + b[i];
                }
            }
        }
        now = k;
        while (now) {
            int p = g[now];
            now -= a[p];
            string add(p, '0');
            if (p == n) s += "0";
            else s += "1" + add;
        }
        cout << s << "\n";
    }
}

void work3() {
    // ios::sync_with_stdio(0);
    // cin.tie(0), cout.tie(0);
    // while (T--) {
    //     cin >> n >> k;
    //     string s;
    //     cin >> s;
    //     int now = n * (n + 1) / 2 - 1;
    //     if (k < now) {cout << "Impossible\n"; continue;}
    //     else if (k == now) {cout << s << "\n"; continue;}
    //     k -= now;
    //     a[n] = n - 1, b[n] = 1;
    //     for (int len = n;; len <= k + n; len++) {
    //         for (int i = 1; i < n; i++) {
    //             a[i] = i * (i + 1) / 2;
    //             b[i] = i;
    //         }

    //         int need = len * (len + 1) / 2 - k;
    //         memset(f, 0x3f, sizeof(f));
    //         f[0] = 0;
    //         for (int i = 1; i <= n; i++) {
    //             for (int j = a[i]; j <= need; j++) {
    //                 if (f[j] > f[j - b[i]] + a[i]) {
    //                     g[j] = i;
    //                     f[j] = f[j - b[i]] + a[i];
    //                 }
    //             }
    //         }
    //     }
        
    //     now = k;
    //     while (now) {
    //         int p = g[now];
    //         now -= a[p];
    //         string add(p, '0');
    //         if (p == n) s += "0";
    //         else s += "1" + add;
    //     }
    //     cout << s << "\n";
    // }
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c >> T;
    // if (1 <= c && c <= 3) work1();
    if (4 <= c && c <= 6) work2();
    else work1();
    // if (7 <= c && c <= 9) work3(); 
    return 0;
}