#include <bits/stdc++.h>
using namespace std;

const int N = 55;
const int M = 550;

struct Node {
    int a, b, c, d, e;
} lst[M][N][M][2];

int c, T, n, K, to[N][2], nm[N], num[N], f[M][N][M][2], Ans[1000010], cnt;
char a[N];

void chk(int &x, int y) { x = min(x, y); }

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int cnt = 0;
    scanf("%d%d", &c, &T);
    while (T--) {
        cnt++;
        memset(nm, 0, sizeof(nm));
        memset(num, 0, sizeof(num));
        memset(to, 0, sizeof(to));

        scanf("%d%d", &n, &K);
        scanf("%s", a + 1);
        // if (cnt != 3) continue;
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= i; j++) {
                bool flag = 0;
                for (int k = 1; k <= j; k++) {
                    if (a[k] != a[i - j + k]) {
                        flag = 1; break;
                    }
                }
                if (flag) continue;
                if (j != 0)
                    nm[i]++;
                // if (i == 23) cout << "j = " << j << endl;
                if (j != n)
                    to[i][a[j + 1] - '0'] = max(to[i][a[j + 1] - '0'], j + 1);
                if (j != n && a[j + 1] == '1') num[i]++;
            }
        }
        memset(f, -245, sizeof(f));
        f[0][0][0][0] = 0;
        // cout << "qwq = " << to[23][0] << " " << to[23][1] << endl;
        for (int i = 0; i <= K; i++) {
            for (int J = n + 1; J >= 0; J--) {
                int j = J;
                if (J == n + 1) j = n - 1;
                for (int k = 0; k <= (K > 500 ? 100 : K); k++) {
                    for (int l = 0; l <= 1; l++) {
                        for (int p = 0; p <= 1; p++) {
                            int x = to[j][p], y = k + (p == 0) * num[j];
                            // if (i == 2 && j == 1 && k == 0 && l == 0)
                            //     cout << "x = " << x << " y = " << y << " " << i + nm[x] + y - (to[j][p] == n) << " " << p << endl;
                            if (to[j][p] != n) {
                                
                                // if (i == 0 && j == 1 && k == 0 && l == 1)
                                        // cout << "qwq " << " f = " << f[i][j][k][l] << " " << i + nm[x] + y << endl;
                                if (i + nm[x] + y <= K && f[i][j][k][l] + 1 < f[i + nm[x] + y][x][y][l]) {
                                    
                                    f[i + nm[x] + y][x][y][l] = f[i][j][k][l] + 1;
                                    lst[i + nm[x] + y][x][y][l] = {i, j, k, l, p};
                                }
                            } else {
                                if (i + nm[x] - 1 + y <= K && f[i][j][k][l] + 1 < f[i + nm[x] - 1 + y][x][y][1]) {
                                    f[i + nm[x] - 1 + y][x][y][1] = f[i][j][k][l] + 1;
                                    lst[i + nm[x] - 1 + y][x][y][1] = {i, j, k, l, p};
                                }
                            }
                        }
                    }
                }
            }
        }
        // for (int i = 0; i <= K; i++)
        //     for (int j = 0; j <= n; j++)
        //         for (int k = 0; k <= K; k++)
        //             for (int l = 0; l <= 1; l++)
        //                 if (f[i][j][k][l] < 1e8 && j >= 23)
        //                 cout << "i = " << i << " j = " << j << " k = " << k << " l = " << l << " f = " << f[i][j][k][l] << endl;
        Node res; int ans = 1e9;
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= K; j++) {
                if (f[K][i][j][1] < ans) {
                    ans = f[K][i][j][1];
                    res = {K, i, j, 1, 0};
                }
            }
        }
        // cout << "res = " << res.a << " " << res.b << " " << res.c << " "<< res.d << endl;
        if (ans > 1e8) {
            printf("Impossible\n");
        } else {
            cnt = 0;
            while (true) {
                if (res.a == 0 && res.b == 0 && res.c == 0 && res.d == 0) {
                    break;
                }
                Ans[++cnt] = lst[res.a][res.b][res.c][res.d].e;
                res = lst[res.a][res.b][res.c][res.d];
                // cout << "res = " << res.a << " " << res.b << " " << res.c << " " << res.d << endl;
            }
            for (int i = cnt; i >= 1; i--)
                printf("%d", Ans[i]);
            printf("\n");
        }
    }
    return 0;
}
/*
0 1
47 496
00000000001011010001101010000011010111110000001

000000000000000001011010001101010000011010111110000001

0 1
3 3
101
*/