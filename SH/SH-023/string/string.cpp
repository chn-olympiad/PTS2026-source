#include<bits/stdc++.h>
using namespace std;
const int N = 205, M = 3005;
int z, T, n, t, p[N], c[N];
char s[N];
bitset<M> b[M][N][2];

bool ck(int m) {
    for (int i = 0; i <= m; i++) for (int j = 0; j <= n; j++) for (int o = 0; o < 2; o++) b[i][j][o].reset();
    for (int j = 0; j <= n; j++) {
        b[m][j][1][t] = 1;
    }
    for (int i = m - 1; i >= 0; i--) {
        for (int j = 0; j <= n; j++) {
            for (int o = 0; o < 2; o++) {
                for (int x = 0; x < 2; x++) {
                    int k = j;
                    while (k && s[k + 1] != '0' + x) k = p[k];
                    if (s[k + 1] == '0' + x) k++;
                    if (x) {
                        if (k == n) b[i][j][o] |= (b[i + 1][k][1] >> (c[k] - 1));
                        else b[i][j][o] |= (b[i + 1][k][o] >> c[k]);
                    }
                    else {
                        int d = (c[j] - c[k] + 1 - (j == n)) * (m - i);
                        if (k == n) b[i][j][o] |= (b[i + 1][k][1] >> (d + c[k] - 1));
                        else b[i][j][o] |= (b[i + 1][k][o] >> (d + c[k]));
                    }
                }
            }
        }
    }
    int j = 0, o = 0, y = 0;
    if (b[0][0][0][0]) {
        for (int i = 0; i < m; i++) {
            for (int x = 0; x < 2; x++) {
                int k = j;
                while (k && s[k + 1] != '0' + x) k = p[k];
                if (s[k + 1] == '0' + x) k++;
                bool bo = 0;
                int j1 = k, o1, y1;
                if (x) {
                    if (k == n) bo = b[i + 1][k][1][y + c[k] - 1], o1 = 1, y1 = y + c[k] - 1;
                    else bo = b[i + 1][k][o][y + c[k]], o1 = o, y1 = y + c[k];
                }
                else {
                    int d = (c[j] - c[k] + 1 - (j == n)) * (m - i);
                    if (k == n) bo = b[i + 1][k][1][y + d + c[k] - 1], o1 = 1, y1 = y + d + c[k] - 1;
                    else bo = b[i + 1][k][o][y + d + c[k]], o1 = o, y1 = d + y + c[k];
                }
                if (bo) {
                    j = j1, o = o1, y = y1;
                    putchar('0' + x);
                    break;
                }
            }
        }
        putchar('\n');
        return 1;
    }
    return 0;
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> z >> T;
    while (T--) {
        cin >> n >> t;
        scanf("%s", s + 1);
        if (n == 1 && s[1] == '0') {
            printf("Impossible\n");
            continue;
        }
        int m;
        if (n == 1) m = t;
        else m = n + t / (n - 1);
        m <<= 1;
        memset(p, 0, sizeof(p));
        memset(c, 0, sizeof(c));
        int k = 0;
        c[1] = 1;
        for (int i = 2; i <= n; i++) {
            while (k && s[k + 1] != s[i]) k = p[k];
            if (s[k + 1] == s[i]) k++;
            p[i] = k;
            for (int x = i; x; x = p[x]) c[i]++;
        }
        bool bo = 0;
        for (int l = 1; l <= m; l++) {
            if (ck(l)) {
                bo = 1;
                break;
            }
        }
        if (!bo) cout << "Impossible\n";
    }
    return 0;
}
