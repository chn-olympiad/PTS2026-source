#include <bits/stdc++.h>

using namespace std;

#define ll long long

const int N = 505;

int a[N], b[N], c[N], d[N], n, m, flag, C, T;

bool check() {
    int l = n + 1, r = n + n;
    for (int i = 1; i <= n; i++) d[n + i] = a[i];
    for (int i = 1; i <= n - m; i++) {
        if (c[i] == 1) d[++r] = d[l] ^ d[l + 1], l += 2;
        else d[--l] = d[r] ^ d[r - 1], r -= 2;
    }
    for (int i = 1; i <= m; i++) {
        if (b[i] != d[l + i - 1]) return false;
    }
    return true;
}

void dfs(int x) {
    if (x == n - m + 1) {
        flag = check();
        return;
    }
    c[x] = 1;
    dfs(x + 1);
    if (flag) return;
    c[x] = 2;
    dfs(x + 1);
}

void work1() {
    while (T--) {
        scanf("%d%d", &n, &m);
        flag = 0;
        for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
        for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
        dfs(1);
        if (flag) {
            printf("Yes\n");
            for (int i = 1; i <= n - m; i++) {
                printf("%d ", c[i]);
            }
            printf("\n");
        } else {
            printf("No\n");
        }
    }
}

void work2() {
    while (T--) {
        scanf("%d%d", &n, &m);
        int x = 0, y;
        for (int i = 1; i <= n; i++) {
            scanf("%d", &y);
            x ^= y;
        }
        scanf("%d", &y);
        if (x == y) {
            printf("Yes\n");
            for (int i = 1; i < n; i++) printf("1 ");
            printf("\n");
        } else {
            printf("No\n");
        }
    }
}

void work3() {
    while (T--) {
        scanf("%d%d", &n, &m);
        int x = 0, y = 0;
        for (int i = 1; i <= n; i++) scanf("%d", &a[i]), x ^= a[i];
        for (int i = 1; i <= m; i++) scanf("%d", &b[i]), y ^= b[i];
        if (x == y) {
            printf("Yes\n");
            for (int i = 1; i <= n - m; i++) {
                printf("1 ");
            }
            printf("\n");
        } else {
            printf("No\n");
        }
        
    }
}

// void work3() {
//     while (T--) {
//         scanf("%d%d", &n, &m);
//         for (int i = 1; i <= n; i++) {
//             scanf("%d", &a[i]);
//             a[i] ^= a[i - 1];
//         }
//         int A, B;
//         scanf("%d%d", &A, &B);
//         if (a[n] != (A ^ B)) {
//             printf("No\n");
//             continue;
//         }
//         int ff = -1, l, r;
//         for (int i = 0; i <= n; i++) {
//             for (int j = i + 1; j <= n; j++) {
//                 int x = i, y = n - j, tmp = ((y - x) % 3 + 3) % 3;
//                 if (tmp == 0) continue;
//                 printf("%d %d %d %d\n", i, j, A, a[i] ^ a[j]);
//                 if (tmp == 1 && (a[i] ^ a[j]) == A) {
//                     ff = 1;
//                     l = i, r = j;
//                     break;
//                 } 
//                 if (tmp == 2 && (a[i] ^ a[j]) == B) {
//                     ff = 2;
//                     l = i, r = j;
//                     break;
//                 }
//             }
//             if (ff != -1) break;
//         }
//         if (ff == -1) {
//             printf("No\n");
//             continue;
//         } else {
//             printf("Yes\n");
//             int x = l, y = n - r;
//             while (x + y > 1) {
//                 if (x >= 2) {
//                     int t = x >> 1;
//                     x = x & 1;
//                     y += t;
//                     while (t--) printf("1 ");
//                 }
//                 if (y >= 2) {
//                     int t = y >> 1;
//                     y = y & 1;
//                     x += t;
//                     while (t--) printf("2 ");
//                 }
//             }
//             if (ff == 1) {
//                 for (int i = 1; i <= )
//             }
//         }
//     }
// }

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%d%d", &C, &T);
    if (1 <= C && C <= 2) work1();
    else if (C == 3) work2();
    else work3();
    return 0;
}