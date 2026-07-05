#include <bits/stdc++.h>
#define fpr(x...) fprintf(stderr,x)
const int N = 210;
int n, T, cid, k, K;
bool flag = 0;
std::string s, t;
void dfs (int step) {
    if (step >= k) {
        bool ok = 0;
        for (int i = 0; i + n - 1 < k; i++)
            if (t.substr (i, n) == s)
                ok = 1;
        if (!ok) return ;
        int cnt = 0;
        for (int l = 0; l < k; l++)
            for (int r = l; r < k; r++)
                if (t.substr (l, r - l + 1) < s)
                    cnt++;
        if (cnt == K) {
            for (int i = 0; i < k; i++) printf ("%c", t[i]);
            printf ("\n");
            flag = 1;
        }
        return ;
    }
    dfs (step + 1);
    if (flag) return ;
    t[step] = '1';
    dfs (step + 1);
    if (flag) return ;
    t[step] = '0';
}
int calc (int x) { return 1ll * x * (x + 1) / 2; }
int main () {
    freopen ("string.in", "r", stdin);
    freopen ("string.out", "w", stdout);
    scanf ("%d%d", &cid, &T);
    while (T--) {
        scanf ("%d%d", &n, &K);
        std::cin >> s;
        if (4 <= cid && cid <= 6) {
            if (n == 1) printf ("Impossible\n");
            else {
                bool flag = 0;
                for (int t = n; t <= 2000; t++) {
                    int sum = 0;
                    for (int i = 1; i <= t; i++) sum += std::min (t, i + n - 2) - i + 1;
                    printf ("sum = %d\n", sum);
                    if (sum == K) {
                        for (int i = 1; i <= t; i++) putchar ('0');
                        putchar ('\n');
                        flag = 1;
                        break;
                    }
                }
                if (!flag) printf ("Impossible\n");
            }
        } else {
            for (int i = 1; i <= 20; i++) t += "0";
            flag = 0;
            for (k = 0; k <= 15; k++) {
                dfs (0);
                if (flag) break;
            }
            if (!flag) printf ("Impossible\n");
        }
    }
    fclose (stdin);
    fclose (stdout);
    return 0;
}