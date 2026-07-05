#include<bits/stdc++.h>
using namespace std;
#define gc getchar
#define pc putchar
#define int long long
int rd() {
    int res = 0, c = gc();
    while (c < 48 || c > 57) c = gc();
    while (48 <= c && c <= 57) res = (res << 3) + (res << 1) + (c ^ 48), c = gc();
    return res;
}
void wr(int x) {
    if (x > 9) wr(x / 10);
    pc(x % 10 + 48);
}
const int maxn = 2e3 + 5;
int n, k;
int s[maxn];
void Read() {
    n = rd(), k = rd();
    int c = gc();
    while (c != 48 && c != 49) c = gc();
    for (int i = 1; i <= n; i ++) s[i] = c ^ 48, c = gc();
}
void S1() {
    // for (int i = 1; i <= n; i ++) cerr << s[i];
    // cerr << '\n';
    for (int m = n; m <= 15; m ++) {
        for (int st = 0; st < 1 << m; st ++) {
            bool flg = true;
            for (int i = 0; i <= m - n; i ++) {
                bool flag = true;
                for (int j = i; j <= n + i - 1; j ++) if (s[j - i + 1] != (st >> j & 1)) {
                    flag = false;
                    break;
                }
                if (flag) {
                    flg = false;
                    break;
                }
            }
            if (flg) continue;
            // if (m == 4 && st == 10) pc('$');
            int cnt = 0;
            for (int i = 0; i < m; i ++) for (int j = i, p = 1; j < m && p <= n; j ++, p ++) {
                if ((st >> j & 1) > s[p]) break;
                if ((st >> j & 1) < s[p]) {
                    cnt += m - j;
                    break;
                }
                if (j - i + 1 < n) cnt ++;
            }
            if (cnt == k) {
                for (int i = 0; i < m; i ++) wr(st >> i & 1);
                // pc('*');
                pc('\n');
                return;
            }
        } 
    }
    puts("Impossible");
}
int ans;
int dfs(int pos, int s, int c, int *st) {
    // if (pos > ans) return maxn * maxn;
    cerr << pos << ' ' << s << ' ' << c << ' ' << st[pos - 1] << '\n';
    if (s + min(c + 1, n - 1) == k) {
        st[pos] = 0;
        ans = min(ans, pos);
        return pos;
    }
    if (s + min(c + 1, n - 1) > k) {
        st[pos] = 1;
        int res = dfs(pos + 1, s, 0, st);
        ans = min(ans, res);
        return res;
    }
    if (s + min(c + 1, n - 1) * 2 > k) {
        int stnow[maxn];
        memcpy(stnow, st, sizeof(stnow));
        stnow[pos] = 0;
        int res = dfs(pos + 1, s + min(c + 1, n - 1), c + 1, stnow);
        ans = min(ans, res);
        st[pos] = 1;
        int x = dfs(pos + 1, s, 0, st);
        if (x < ans) {
            ans = x;
            return x;
        }
        memcpy(st, stnow, sizeof(st));
        return res;
    }
    st[pos] = 0;
    return dfs(pos + 1, s + min(c + 1, n - 1), c + 1, st);
}
int st[maxn];
void S2() {
    int m, sum = 0, cnt = 0;
    for (m = 1; m <= n; m ++) cnt ++, sum += min(cnt, n - 1);
    if (sum == k) {
        for (int i = 1; i <= m; i ++) wr(st[i]);
        pc('\n');
        return;
    }
    if (sum > k) {
        puts("Impossible");
        return;
    }
    ans = maxn * maxn;
    dfs(n + 1, sum, cnt, st);
    if (ans == maxn * maxn) {
        puts("Impossible");
        return;
    }
    for (int i = 1; i <= ans; i ++) wr(st[i]);
    pc('\n');
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c = rd(), T = rd();
    while (T --) {
        // cerr << '*';
        Read();
        if (c <= 3) S1();
        else if (c <= 6) S2();
    }
}
/*
0 1
3 9
101
*/