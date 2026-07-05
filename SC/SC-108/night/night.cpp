#include <cstdio>
#include <vector>
#include <random>

const int N = 509;

int c, T, n, m;

int a[N], b[N], f[N];

std::mt19937 rnd(61655);

int Abs(int x) {
    return x < 0 ? -x : x;
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    scanf("%d%d", &c, &T);

    while (T --) {
        scanf("%d%d", &n, &m);
        int x = 0, y = 0;
        for (int i = 1; i <= n; i++) 
            scanf("%d", &a[i]), x ^= a[i];
        for (int i = 1; i <= m; i++)
            scanf("%d", &b[i]), y ^= b[i];
        if (n < m || x != y) {
            printf("No\n");
            continue;
        }
        if (c < 3) {
            int d = n - m, e = 1 << d;
            for (int i = 0; i < e; i++) {
                int p = i, l = 251 + 1, r = 251 + n, flag = true;
                std::vector<int> ans, num;
                while (p > 0) {
                    num.emplace_back(p % 2);
                    p /= 2;
                }
                for (int j = num.size(); j < d; j++)
                    num.emplace_back(0);
                for (int j = 1; j <= n; j++)
                    f[251 + j] = a[j];
                for (auto it : num) {
                    if (it == 1) {
                        f[--l] = f[r] ^ f[r - 1];
                        r -= 2;
                        ans.emplace_back(2);
                    }
                    else {
                        f[++r] = f[l] ^ f[l + 1];
                        l += 2;
                        ans.emplace_back(1);
                    }
                    p /= 2;
                }
                for (int j = l, o = 1; j <= r; j++, o++) {
                    if (f[j] != b[o]) {
                        flag = false;
                        break;
                    }
                }
                if (flag) {
                    printf("Yes\n");
                    for (auto it : ans)
                        printf("%d ", it);
                    printf("\n");
                    break;
                }
                if (i == e - 1) 
                    printf("No\n");
            }
        }
        else if (c == 3) {
            printf("Yes\n");
            for (int i = 1; i <= n - m; i++)
                printf("1 ");
            printf("\n");
            continue;
        }
        else {
            int d = n - m, Not = 1;
            for (int i = 1; i <= 61600; i++) {
                int cd = d, l = 251 + 1, r = 251 + n, flag = true;
                std::vector<int> ans;
                for (int j = 1; j <= n; j++)
                    f[251 + j] = a[j];
                while (cd --) {
                    int rd = Abs(rnd());
                    if (rd % 2 == 1) {
                        f[--l] = f[r] ^ f[r - 1];
                        r -= 2;
                        ans.emplace_back(2);
                    }
                    else {
                        f[++r] = f[l] ^ f[l + 1];
                        l += 2;
                        ans.emplace_back(1);
                    }
                }
                for (int j = l, o = 1; j <= r; j++, o++) {
                    if (f[j] != b[o]) {
                        flag = false;
                        break;
                    }
                }
                if (flag) {
                    printf("Yes\n");
                    for (auto it : ans)
                        printf("%d ", it);
                    printf("\n");
                    Not = 0;
                    break;
                }
            }
            if (Not)
                printf("No\n");
        }
    }

    fclose(stdin);
    fclose(stdout);
    
    return 0;
}