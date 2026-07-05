#include <cstdio>
#include <algorithm>
const int N = 20005;
char s[N];
char t[N];
int n, k;
int ansL;
char ans[N];
bool check(int L) {
    int cnt = 0;
    for(int l = 1; l <= L; l++) {
        for(int r = l; r <= L; r++) {
            // if(r - l + 1 < n) cnt++;
            // // else if(r - l + 1 > n) continue;
            // else {
                int flag = 0;
                for(int i = 1; i <= std::min(n, r - l + 1); i++) {
                    if(t[l + i - 1] < s[i]) {
                        flag = 1;
                        break;
                    } else if(t[l + i - 1] > s[i]) {
                        flag = 2;
                        break;
                    }
                }
                if(flag == 1 || (flag == 0 && r - l + 1 < n)) cnt++;
            // }
        }
    }
    if(cnt != k) return 0;
    for(int i = 1; i <= L - n + 1; i++) {
        bool fla = 1;
        for(int j = 1; j <= n; j++) {
            if(s[j] != t[i + j - 1]) {
                fla = 0;
                break;
            }
        }
        if(fla) return 1;
    }
    return 0;
}
void dfs(int x) {
    if(x - 1 >= ansL || x - 1 > 15) return ;
    // puts("now : ");
    // for(int i = 1; i <= x - 1; i++) putchar(t[i]);
    // puts("");
    if(check(x - 1)) {
        ansL = x - 1;
        for(int i = 1; i < x; i++) ans[i] = t[i];
        return ;
    }
    t[x] = '0';
    dfs(x + 1);
    t[x] = '1';
    dfs(x + 1);
}
int f[N][2];
int num(int x) {
    if(x <= n - 1) return x * (x + 1) / 2;
    else return (x - (n - 1)) * (n - 1) + (n - 1) * n / 2;
}
int main() {
    // xyy
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, T;
    scanf("%d%d", &c, &T);
    while(T--) {
        scanf("%d%d", &n, &k);
        scanf("%s", s + 1);
        if(c <= 3) {
            ansL = 100;
            dfs(1);
            if(ansL == 100) {
                puts("Impossible");
            } else {
                for(int i = 1; i <= ansL; i++) putchar(ans[i]);
                puts("");
            }
        } else if(c <= 6) {
            f[0][1] = 100000000;
            for(int i = 1; i <= k; i++) {
                f[i][0] = 100000000;
                for(int j = 1; j <= i; j++) {
                    if(num(j) > i) break;
                    if(num(j) == i) f[i][0] = std::min(f[i][0], j);
                    else f[i][0] = std::min(f[i][0], f[i - num(j)][0] + j + 1);
                }
                f[i][1] = 100000000;
                for(int j = 1; j <= i; j++) {
                    if(num(j) > i) break;
                    if(num(j) == i && j >= n) f[i][1] = std::min(f[i][1], j);
                    else f[i][1] = std::min(f[i][1], f[i - num(j)][(j < n)] + j + 1);
                }
            }
            if(f[k][1] < 100000000) {
                int i = k, a = 1;
                int id = 0;
                while(i) {
                    if(!a) {
                        for(int j = 1; j <= i; j++) {
                            if(num(j) > i) break;
                            if(num(j) == i) {
                                for(int x = 1; x <= j; x++) {
                                    ans[++id] = '0';
                                }
                                i = 0;
                                break;
                            }
                            if(f[i - num(j)][0] + j + 1 == f[i][0]){
                                for(int x = 1; x <= j; x++) {
                                    ans[++id] = '0';
                                }
                                ans[++id] = '1';
                                i -= num(j);
                                break;
                            }
                        }
                    } else {
                        for(int j = 1; j <= i; j++) {
                            if(num(j) > i) break;
                            if(num(j) == i && j >= n) {
                                for(int x = 1; x <= j; x++) {
                                    ans[++id] = '0';
                                }
                                i = 0;
                                break;
                            }
                            if(f[i - num(j)][1] + j + 1 == f[i][1]){
                                for(int x = 1; x <= j; x++) {
                                    ans[++id] = '0';
                                }
                                ans[++id] = '1';
                                i -= num(j);
                                if(j >= n) a = 0;
                                break;
                            }
                        }
                    }
                    
                }
                while(id) putchar(ans[id--]);
                puts("");
            } else {
                puts("Impossible");
            }
        }
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}