#include <iostream>
#include <deque>
using namespace std;
const int maxn = 255;
int C, T, n, m;
int a[maxn], b[maxn], s[maxn];
deque<int> que;
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%d%d", &C, &T);
    while (T--) {
        scanf("%d%d", &n, &m);
        int sx = 0, sy = 0;
        for (int i = 1; i <= n; i++) {
            scanf("%d", &a[i]);
            sx ^= a[i];
            s[i] = s[i - 1] ^ a[i];
        }
        for (int i = 1; i <= m; i++) {
            scanf("%d", &b[i]);
            sy ^= b[i];
        }
        if (sx != sy) {
            puts("No");
            continue;
        }
        if (m == 1) {
            puts("Yes");
            for (int i = 1; i <= n - m; i++) printf("1 ");
            puts("");
            continue;
        }
        if (m == 2) {
            int ok = 0, L, R, M;
            for (int i = 1; i <= n; i++) {
                for (int j = i; j <= n; j++) {
                    int l = i - 1, r = n - j, m = j - i + 1;
                    if (m % 3 == 0) continue;
                    if (l % 3 == r % 3) continue;
                    if (r % 3 == l % 3 + 1 || r % 3 + 2 == l % 3) {
                        // mid left
                        if (m % 3 == 1 && (s[i - 1] ^ s[j]) == b[1]) {
                            ok = 1; L = l, R = r, M = m; break;
                        }
                        if (m % 3 == 2 && (s[i - 1] ^ s[j]) == b[2]) {
                            ok = 1; L = l, R = r, M = m; break;
                        }
                    } else {
                        // mid right
                        if (m % 3 == 2 && (s[i - 1] ^ s[j]) == b[1]) {
                            ok = 1; L = l, R = r, M = m; break;
                        }
                        if (m % 3 == 1 && (s[i - 1] ^ s[j]) == b[2]) {
                            ok = 1; L = l, R = r, M = m; break;
                        }
                    }
                }
                if (ok == 1) break;
            }
            if (!ok) {
                puts("No");
                continue;
            }
            puts("Yes");
            while (L + R >= 2) {
                if (R >= 2) R -= 2, printf("2 "), L++;
                else if (L >= 2) L -= 2, printf("1 "), R++;
            }
            int op = 0;
            if (L == 0) op = 1, L = M, R = 0;
            else op = 2, L = 0, R = M;
            while (L + R >= 2) {
                if (R >= 2) R -= 2, printf("2 "), L++;
                else if (L >= 2) L -= 2, printf("1 "), R++;
            }
            puts("");
            continue;
        }
        if (n <= 16 && m <= 16) {
            int res = 0;
            for (int i = 0; i < (1 << (n - m)); i++) {
                que.clear();
                for (int j = 1; j <= n; j++) que.push_back(a[j]);
                for (int j = 0; j < n - m; j++) {
                    if ((i >> j) & 1) {
                        int x = que.back(); que.pop_back();
                        int y = que.back(); que.pop_back();
                        que.push_front(x ^ y);
                    } else {
                        int x = que.front(); que.pop_front();
                        int y = que.front(); que.pop_front();
                        que.push_back(x ^ y);
                    }
                }
                int ok = 1;
                for (int j = 1; j <= m; j++) {
                    if (que.front() != b[j]) {
                        ok = 0; break;
                    }
                    que.pop_front();
                }
                if (ok) {
                    res = 1;
                    puts("Yes");
                    for (int j = 0; j < n - m; j++) {
                        printf("%d ", 1 + ((i >> j) & 1));
                    }
                    puts("");
                    break;
                }
            }
            if (!res) puts("No");
        }
    }
    return 0;
}
