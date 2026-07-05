#include <cstdio>
#include <deque>
#include <vector>
using namespace std;
int c, t, n, m;
int a[310], b[310];
deque<int> v;
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%d%d", &c, &t);
    while (t--) {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i++) {
            scanf("%d", &a[i]);
        }
        for (int i = 1; i <= m; i++) {
            scanf("%d", &b[i]);
        }
        int tmp = 0;
        for (int i = 1; i <= n; i++) {
            tmp ^= a[i];
        }
        for (int i = 1; i <= m; i++) {
            tmp ^= b[i];
        }
        if (tmp) {
            printf("No\n");
            continue;
        }
        if (n - m <= 16) {
            int ans = -1;
            for (int i = 0; i < (1 << (n - m)); i++) {
                v.clear();
                for (int j = 1; j <= n; j++) {
                    v.push_back(a[j]);
                }
                for (int j = n - m - 1; j >= 0; j--) {
                    if (!((i >> j) & 1)) {
                        int a = v.front();
                        v.pop_front();
                        int b = v.front();
                        v.pop_front();
                        v.push_back(a ^ b);
                    } else {
                        int a = v.back();
                        v.pop_back();
                        int b = v.back();
                        v.pop_back();
                        v.push_front(a ^ b);
                    }
                }
                bool flag = true;
                for (int j = 1; j <= m; j++) {
                    int x = v.front();
                    v.pop_front();
                    if (x != b[j]) {
                        flag = false;
                        break;
                    }
                }
                if (flag) {
                    ans = i;
                    break;
                }
            }
            if (ans == -1) {
                printf("No\n");
            } else {
                printf("Yes\n");
                for (int i = n - m - 1; i >= 0; i--) {
                    if ((ans >> i) & 1) {
                        printf("2 ");
                    } else {
                        printf("1 ");
                    }
                }
                printf("\n");
            }
        } else if (m == 1) {
            printf("Yes\n");
            for (int i = 1; i <= n - m; i++) {
                printf("1 ");
            }
            printf("\n");
        } else if (m == 2) {
            int cb;
            if (n % 3 == 0) {
                cb = 1;
            } else if (n % 3 == 1) {
                cb = 0;
            } else {
                cb = 2;
            }
            bool flag = false;
            for (int i = 1; i <= n; i++) {
                if (i % 3 == cb) {
                    int now = 0;
                    for (int j = i; j <= n + i - 2; j++) {
                        now ^= a[(j - 1) % n + 1];
                        if (now == b[2]) {
                            flag = true;
                        }
                    }
                }
            }
            if (flag) {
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
    return 0;
}
