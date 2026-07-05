#include <iostream>
#include <vector>
#include <cstring>
using namespace std;
const int maxn = 205, maxm = 3005;
int C, T;
int n, k;
string c;
void output(int x, int y) {
    while (y--) putchar('0' + x);
}
int dp[maxm], lst[maxm], ty[maxm];
string get(int x, int r, int l) {
    string res = "";
    for (int i = r; i >= l; i--) {
        res += ((x >> i) & 1) + '0';
    }
    return res;
}
bool check(int x, int len) {
    int ok = 0;
    for (int i = len - 1; i >= n - 1; i--) {
        if (get(x, i, i - n + 1) == c) {
            ok = 1; break;
        }
    }
    if (!ok) return false;
    int cnt = 0;
    for (int i = 0; i < len; i++) {
        string res = "";
        for (int j = i; j >= 0; j--) {
            res += '0' + ((x >> j) & 1);
            if (res < c) cnt++;
            if (cnt > k) return false;
        }
    }
    if (cnt == k) return true;
    return false;
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d%d", &C, &T);
    while (T--) {
        scanf("%d%d", &n, &k);
        cin >> c;
        if (C >= 1 && C <= 3) {
            int ok = 0;
            for (int i = n; i <= 15; i++) {
                for (int j = 0; j < (1 << 15); j++) {
                    if (check(j, i)) {
                        for (int k = i - 1; k >= 0; k--) {
                            printf("%d", (j >> k) & 1);
                        } puts(""); ok = 1; break;
                    }
                }
                if (ok) break;
            }
            if (!ok) puts("Impossible");
            continue;
        }
        if (C >= 4 && C <= 6) {
            if (n * (n + 1) / 2 - 1 > k) puts("Impossible");
            else {
                k -= n * (n + 1) / 2 - 1;
                memset(dp, 0x3f, sizeof dp);
                memset(lst, 0, sizeof lst); memset(ty, 0, sizeof ty);
                dp[0] = 0;
                for (int i = n - 1; i <= k; i++) {
                    if (dp[i - (n - 1)] + 1 < dp[i]) {
                        dp[i] = dp[i - (n - 1)] + 1;
                        lst[i] = i - (n - 1); ty[i] = -1;
                    }
                }
                for (int i = 1; i <= n - 1; i++) {
                    for (int j = i * (i + 1) / 2; j <= k; j++) {
                        if (dp[j - i * (i + 1) / 2] + i + 1 < dp[j]) {
                            dp[j] = dp[j - i * (i + 1) / 2] + i + 1;
                            lst[j] = j - i * (i + 1) / 2; ty[j] = i;
                        }
                    }
                }
                if (dp[k] == 0x3f3f3f3f) {
                    puts("Impossible");
                    continue;
                }
                output(0, n);
                int x = k;
                while (x) {
                    if (ty[x] == -1) output(0, 1);
                    x = lst[x];
                }
                x = k;
                while (x) {
                    if (ty[x] != -1) output(1, 1), output(0, ty[x]);
                    x = lst[x];
                }
                puts("");
            }
            continue;
        }

    }
    return 0;
}
