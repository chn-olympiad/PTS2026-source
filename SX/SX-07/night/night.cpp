#include<bits/stdc++.h>
using namespace std;
inline int read() {
    int x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || ch > '9') {
        if(ch == '-')   f = -1;
        ch = getchar();
    }
    while(ch >= '0' && ch <= '9') {
        x = (x << 3) + (x << 1) + ch - '0';
        ch = getchar();
    }
    return x * f;
}
int Tesc, n, m, a[1005], b[1005], op[1005], c[1005];
bool isans;
bool check() {
    int L = n + 1, R = 2 * n;
    for(int i = 1; i <= n; ++i) {
        c[n + i] = a[i];
    }
    for(int i = 1; i <= n - m; ++i) {
        if(op[i] == 1) {
            int tmp = (c[L] ^ c[L + 1]);
            c[++R] = tmp;
            L += 2;
        }
        else {
            int tmp = (c[R] ^ c[R - 1]);
            c[--L] = tmp;
            R -= 2;
        }
    }
    for(int i = 1; i <= m; ++i) {
        if(b[i] != c[i + L - 1])    return false;
    }
    return true;
}
void dfs(int step) {
    if(step == n - m + 1) {
        if(check()) {
            isans = true;
        }
        return;
    }
    op[step] = 1;
    dfs(step + 1);
    if(isans)   return;
    op[step] = 2;
    dfs(step + 1);
    return;
}
void work() {
    n = read(); m = read();
    for(int i = 1; i <= n; ++i) {
        a[i] = read();
    }
    for(int i = 1; i <= m; ++i) {
        b[i] = read();
    }
    isans = false;
    dfs(1);
    if(isans) {
        printf("Yes\n");
        for(int i = 1; i <= n - m; ++i) {
            printf("%d ", op[i]);
        }
        printf("\n");
    }
    else {
        printf("No\n");
    }
    return;
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    Tesc = read();int T = read();
    while(T--) {
        work();
    }
    return 0;
}
//recollector