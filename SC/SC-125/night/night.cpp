#include <bits/stdc++.h>
const int N = 300;
int cid, T, n, m, a[N], b[N], ans[N], tans;
bool flag = 0;
void dfs (int cnt) {
    if (cnt == m) {
        bool x = 1;
        for (int i = 1; i <= m; i++)
            if (a[i] != b[i])
                x = 0;
        if (x) {
            flag = 1;
            printf ("Yes\n");
            for (int i = 1; i <= tans; i++) printf ("%d ", ans[i]);
            printf ("\n");
        }
        return ;
    }
    int tmp[20];
    for (int i = 1; i <= cnt; i++) tmp[i] = b[i];
    int x = b[cnt] ^ b[cnt - 1];
    for (int i = cnt - 2; i >= 1; i--) b[i + 1] = b[i];
    b[1] = x;
    ans[++tans] = 2;
    dfs (cnt - 1);
    if (flag) return ;
    tans--;
    for (int i = 1; i <= cnt; i++) b[i] = tmp[i];
    x = b[1] ^ b[2];
    for (int i = 1; i <= cnt - 2; i++) b[i] = b[i + 2];
    b[cnt - 1] = x;
    ans[++tans] = 1;
    dfs (cnt - 1);
    if (flag) return ;
    tans--;
    for (int i = 1; i <= cnt; i++) b[i] = tmp[i];
}
int main () {
    freopen ("night.in", "r", stdin);
    freopen ("night.out", "w", stdout);
    scanf ("%d%d", &cid, &T);
    while (T--) {
        scanf ("%d%d", &n, &m);
        int s1 = 0, s2 = 0;
        for (int i = 1; i <= n; i++) scanf ("%d", &b[i]), s1 ^= b[i];
        for (int i = 1; i <= m; i++) scanf ("%d", &a[i]), s2 ^= a[i];
        if (s1 != s2) printf ("No\n");
        else if (n <= 16) {
            tans = 0;
            if (n == 1) printf ("Yes\n");
            else {
                flag = 0;
                dfs (n);
                if (!flag) printf ("No\n");                
            }
        } else {
            printf ("Yes\n");
            for (int i = 1; i <= n - m; i++) printf ("1 ");
            printf ("\n");
        }
    }
    fclose (stdin);
    fclose (stdout);
    return 0;
}