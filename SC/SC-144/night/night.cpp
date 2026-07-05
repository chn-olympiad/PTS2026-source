#include <cstdio>
const int N = 255;
int a[N], b[N];
int n, m;
int c[N << 2], l, r;
int d[N];
bool check() {
    for(int i = 1; i <= m; i++) {
        if(c[l + i - 1] != b[i]) return 0;
    }
    return 1;
}
int ansok, ans[N];
void dfs(int x) {
    if(ansok) return ;
    if(x == n - m + 1) {
        if(check()) {
            ansok = 1;
            for(int i = 1; i <= n - m; i++) ans[i] = d[i];
        }
        return ;
    }
    {
        int t1 = c[l], t2 = c[l + 1];
        l += 2;
        r++;
        c[r] = t1 ^ t2;
        d[x] = 1;
        dfs(x + 1);
        l -= 2;
        r--;
        c[l] = t1, c[l + 1] = t2;
    }
    {
        int t1 = c[r], t2 = c[r - 1];
        r -= 2;
        l--;
        c[l] = t1 ^ t2;
        d[x] = 2;
        dfs(x + 1);
        r += 2;
        l++;
        c[r] = t1, c[r - 1] = t2;
    }
    
}
int main() {
    // xyy
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int sid, T;
    scanf("%d%d", &sid, &T);
    while(T--) {
        scanf("%d%d", &n, &m);
        for(int i = 1; i <= n; i++) scanf("%d", &a[i]);
        for(int i = 1; i <= m; i++) scanf("%d", &b[i]);
        if(m == 1) {
            int t = 0;
            for(int i = 1; i <= n; i++) t ^= a[i];
            if(t != b[1]) puts("No");
            else {
                puts("Yes");
                for(int i = 1; i < n - m; i++) printf("2 ");
                puts("");
            }
            continue;
        } else {
            l = n, r = n + n - 1;
            for(int i = 1; i <= n; i++) c[l + i - 1] = a[i];
            ansok = 0;
            dfs(1);
            if(ansok) {
                puts("Yes");
                for(int i = 1; i <= n - m; i++) printf("%d ", ans[i]);
                puts("");
            } else {
                puts("No");
            }
        }
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}