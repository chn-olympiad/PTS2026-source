#include <bits/stdc++.h>
using namespace std;

int c, T, n, k;
char s[205], t[20];
bool check(int m);
void solveA();
void solveB();

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d %d", &c, &T);
    while (T--) {
        scanf("%d %d", &n, &k);
        scanf("%s", s + 1);
        if (c >= 1 && c <= 3) solveA();
        else solveB();
    }
    return 0;
}

bool check(int m) {
    int cnt = 0;
    for (int st = 1; st <= m; st ++) {
        for (int i = 1, j = st; i <= n && j <= m; i ++, j ++) {
            if (s[i] > t[j]) {
                cnt += (m - j + 1);
                break;
            }
            if (s[i] < t[j]) {
                break;
            }
            if (i != n) cnt ++;
        }
    }
    return (cnt == k);
}
void solveA() {
    // solveA
    bool found = 0;
    for (int len = n; len <= 15; len ++) if (!found) {
        for (int i = 0; i < (1 << (len - n)); i ++) {
            for (int lft = 0; lft <= len - n; lft ++) if (!found) {
                int rgt = len - n - lft;
                for (int k = 0; k < lft; k ++) if (!found) {
                    if ((i >> k) & 1) {
                        t[k + 1] = '1';
                    } else {
                        t[k + 1] = '0';
                    }
                }
                for (int k = lft + 1; k <= lft + n; k ++)
                    t[k] = s[k - lft];
                for (int k = 0; k < rgt; k ++) {
                    if ((i >> (k + lft + 1)) & 1) {
                        t[k + n + lft + 1] = '1';
                    } else {
                        t[k + n + lft + 1] = '0';
                    }
                }
                t[len + 1] = '\0';
                if (check(len)) {
                    found = true;
                    printf("%s\n", t + 1);
                    break;
                }
            }
        }
    }
    if (!found) printf("Impossible\n");
    return;
}
int add[3005], frm[3005], m, id[3005]; 
void solveB() {
    if ((n * (n + 1) / 2 - 1) > k) {
        printf("Impossible\n");
        return;
    }
    add[0] = 0; add[1] = 2;
    for (int i = 2; i <= k; i ++) {
        add[i] = 2e9;
        for (int j = 2; j < n && (j * (j - 1) / 2) <= i; j ++) {
            if ((add[i - (j * (j - 1) / 2)] + j) < add[i]) {
                add[i] = add[i - (j * (j - 1) / 2)] + j;
                frm[i] = j;
            }
        }
    }
    int len = 2e9, lft = k - (n * (n + 1) / 2 - 1), lftadd = -1;
    if (lft == 0) {
        printf("%s\n", s + 1);
        return;
    }
    for (int i = 0; i <= k / (n - 1); i ++) {
        if ((n - 1) * i <= lft) {
            if ((i + n + add[lft - (n - 1) * i]) < len) {
                len = i + n + add[lft - (n - 1) * i];
                lftadd = i;
            }
        }
    }
    for (int i = 1; i <= lftadd + n; i ++) printf("0");
    int pos = lft - (n - 1) * lftadd;
    m = 0;
    while (pos) {
        id[++m] = frm[pos];
        pos -= (frm[pos] * (frm[pos] - 1) / 2);
    }
    for (int i = m; i >= 1; i --) {
        printf("1");
        for (int j = 1; j < id[i]; j ++) printf("0");
    }
    printf("\n");
}
