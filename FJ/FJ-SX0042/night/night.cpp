// just do it!
#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int c, T, n, m;
int a[N], b[N];

int qwq[N];
inline bool chk(int S, int i) { return (S >> i) & 1; }
void sub1() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
    int c = n - m;
    for (int S = 0; S < (1 << c); S++) {
        int l = 50, r = 49;
        for (int i = 1; i <= n; i++) qwq[++r] = a[i];
        for (int i = 1; i <= c; i++) {
            if (chk(S, i - 1)) qwq[++r] = qwq[l] ^ qwq[l + 1], l += 2;
            else qwq[--l] = qwq[r] ^ qwq[r - 1], r -= 2;
        }
        bool flag = 1;
        for (int i = l; i <= r; i++) flag &= (b[i - l + 1] == qwq[i]);
        if (flag) {
            puts("Yes");
            for (int i = 1; i <= c; i++) putchar(chk(S, i - 1) ? '1' : '2'), putchar(' ');
            putchar('\n');
            return;
        }
    }
    puts("No");
}

inline void sub2() {
    int sum1 = 0, sum2 = 0;
    for (int i = 1; i <= n; i++) sum1 ^= a[i], sum2 ^= b[i];
    if (sum1 ^ sum2) return puts("No"), void();
    puts("Yes");
    for (int i = 1; i <= n - m; i++) putchar('1'), putchar(' ');
    puts("");
}

// int x[N << 2];
// vector<int> opt;
// inline void rt1(int &l, int &r) { x[l + 3] = x[l] ^ x[l + 1] ^ x[l + 2] ^ x[l + 3], l += 3, opt.push_back(1), opt.push_back(1), opt.push_back(2); }
// inline void rt2(int &l, int &r) { x[++r] = x[l] ^ x[l + 1], l += 2, opt.push_back(1); }
// inline void lt1(int &l, int &r) { x[r - 3] = x[r] ^ x[r - 1] ^ x[r - 2] ^ x[r - 3], r -= 3, opt.push_back(2), opt.push_back(2), opt.push_back(1); }
// inline void lt2(int &l, int &r) { x[--l] = x[r] ^ x[r - 1], r -= 2, opt.push_back(2); }
// inline bool check(int L, int R) {
//     // int l = 1, r = n, c1 = 0, c2 = 0;
//     // for (int i = 1; i <= n; i++) x[i] = a[i];
//     // while (L - l >= 4) x[l + 3] = x[l] ^ x[l + 1] ^ x[l + 2] ^ x[l + 3], l += 3, c1++;
//     // while (r - R >= 4) x[r - 3] = x[r] ^ x[r - 1] ^ x[r - 2] ^ x[r - 3], r -= 3, c2++;
//     // int len = r - l + 1, c = len - m;
//     // for (int i = 1; i <= len; i++) x[i] = x[l + i - 1];
    
//     // for (int S = 0; S < (1 << c); S++) {
//     //     l = 50, r = 49;
//     //     for (int i = 1; i <= len; i++) qwq[++r] = x[i];
//     //     for (int i = 1; i <= c; i++) {
//     //         if (chk(S, i - 1)) qwq[++r] = qwq[l] ^ qwq[l + 1], l += 2;
//     //         else qwq[--l] = qwq[r] ^ qwq[r - 1], r -= 2;
//     //     }
//     //     bool flag = 1;
//     //     for (int i = l; i <= r; i++) flag &= (b[i - l + 1] == qwq[i]);
//     //     if (flag) {
//     //         puts("Yes");
//     //         for (int i = 1; i <= c1; i++) printf("1 1 2 ");
//     //         for (int i = 1; i <= c2; i++) printf("2 2 1 ");
//     //         for (int i = 1; i <= c; i++) putchar(chk(S, i - 1) ? '1' : '2'), putchar(' ');
//     //         putchar('\n');
//     //         return 1;
//     //     }
//     // }
//     // return 0;
//     int l = 300, r = 299;
//     for (int i = 1; i <= n; i++) x[++r] = a[i];
//     L += 299, R += 299;
//     opt.clear();
//     bool rev = 0;
//     if (L - l == 1 && r - R == 1) return 0;
//     if (L - l == 1) reverse(a + l, a + r + 1), rev = 1;
    
//     // delete part 1
//     if (((L - l) & 1) && L - l >= 4) rt1(l, r);
//     while (L - l) rt2(l, r);
// }
// void sub3() {
//     scanf("%d%d", &n, &m);
//     for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
//     for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
//     for (int i = 1; i <= n; i++) {
//         int sum = 0;
//         for (int j = i; j <= n; j++) {
//             sum ^= a[j];
//             if (sum == b[1] || sum == b[2]) {
//                 // cout << "! " << i << ' ' << j << endl;
//                 if (check(i, j)) return;
//             }
//         }
//     }
//     puts("No");
// }

void solve() {
    if (1 <= c && c <= 2) return sub1(), void();
    if (c == 3) return sub2(), void();
    // if (4 <= c && c <= 6) return sub3(), void();
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%d%d", &c, &T);
    while (T--) solve();
    return 0;
}
/*
0 1
7 2
3 3 5 6 1 2 8
11 3
*/