#include <bits/stdc++.h>
#define ll long long
using namespace std;
inline ll Read() {
    int sig = 1; ll x = 0; char c = getchar();
    while(!isdigit(c)) { if(c == '-') sig = -1; c = getchar(); }
    while(isdigit(c)) x = (x << 3) + (x << 1) + (c ^ '0'), c = getchar();
    return x * sig;
}
void Write(ll x) {
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) Write(x / 10);
    putchar(x % 10 + 48);
}
const int N = 255;
int C, n, m, a[N], b[N];
namespace bf {
    int top, op[N], c[N];
    bool suc = false;
    void Dfs(int l, int r) {
        if(r - l + 1 == m) {
            int i;
            for(i = 1; i <= m; i++) if(b[i] != c[l + i - 1]) return ;
            printf("Yes\n");
            for(i = 1; i <= top; i++) Write(op[i]), putchar(' ');
            putchar('\n'), suc = true; return ;
        }
        int x = c[l], y = c[l + 1];
        c[++r] = x ^ y, l += 2, op[++top] = 1, Dfs(l, r);
        if(suc) return ;
        else r--, c[--l] = y, c[--l] = x, top--;
        x = c[r], y = c[r - 1];
        c[--l] = x ^ y, r -= 2, op[++top] = 2, Dfs(l, r);
        if(suc) return ;
        else l++, c[++r] = y, c[++r] = x, top--;
    }
    void Solve() {
        int i; suc = false, top = 0;
        for(i = n + 1; i <= n * 2; i++) c[i] = a[i - n];
        Dfs(n + 1, n * 2);
        if(!suc) printf("No\n");
    }
}
namespace m1 {
    void Solve() {
        int i, xs = 0;
        for(i = 1; i <= n; i++) xs ^= a[i];
        if(xs == b[1]) {
            printf("Yes\n");
            for(i = 1; i < n; i++) printf("1 ");
            printf("\n");
        }
        else printf("No\n");
    }
}
void Solve() {
    int i; n = Read(), m = Read();
    for(i = 1; i <= n; i++) a[i] = Read();
    for(i = 1; i <= m; i++) b[i] = Read();
    if(m == 1) m1::Solve();
    else if(n <= 16) bf::Solve();
}
int main() {
    freopen("night.in", "r", stdin), freopen("night.out", "w", stdout);
    C = Read();
    int T = Read();
    while(T--) Solve();
}