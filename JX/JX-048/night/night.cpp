#include<bits/stdc++.h>
using namespace std;

#define tp template<typename T>
#define tpp template<typename T, typename ...T1>
#define tpvoid tp void
#define tppvoid tpp void
#define bug(x) {std::cerr << #x << ":" << x << "   ";}
#define _t(x) {std::cerr << x;}
#define _b {std::cerr << ' ';}
#define _n {std::cerr << '\n';}

tpvoid read(T &x) {
    x = 0;
    char c = getchar(), f = 'a';
    while(c < '0' || c > '9') {
        if(!(c ^ '-')) f = 'b';
        c = getchar();
    }
    while(c >= '0' && c <= '9') {
        x = (x << 1) + (x << 3) + (c ^ '0');
        c = getchar();
    }
    if(f ^ 'a') x = -x;
}
tppvoid read(T &x, T1 &...x1) {read(x); read(x1...);}

int tid;

int n, m;
constexpr int maxn = 255;
constexpr int maxm = 255;
int a[maxn << 1], b[maxm];

bool okay;
int op[maxn];
void dfs(int dep, int all, int l, int r) {
    if(dep > all) {
        bool fl = true;
        for(int i = l, j = 1; j <= m; i ++, j ++) {
            if(a[i] ^ b[j]) {
                fl = false;
                break;
            }
        }
        if(fl) {
            okay = true;
        }
        return;
    }
    op[dep] = 1;
    int k1 = a[l], k2 = a[l + 1], k3 = a[r + 1];
    a[r + 1] = a[l] ^ a[l + 1];
    dfs(dep + 1, all, l + 2, r + 1);
    a[l] = k1, a[l + 1] = k2, a[r + 1] = k3;
    if(okay) return;
    op[dep] = 2;
    k1 = a[r - 1], k2 = a[r], k3 = a[l - 1];
    a[l - 1] = a[r - 1] ^ a[r];
    dfs(dep + 1, all, l - 1, r - 2);
    a[r - 1] = k1, a[r] = k2, a[l - 1] = k3;
}
void baobao() {
    for(int i = (n << 1); i > n; i --) a[i] = a[i - n];
    int len = n - m;
    okay = false;
    dfs(1, len, n + 1, n << 1);
    if(okay) {
        printf("Yes\n");
        for(int i = 1; i <= len; i ++) printf("%d%c", op[i], i ^ len ? ' ' : '\n');
    }
    else printf("No\n");
}

void alll() {
    int fl = a[1];
    for(int i = 2; i <= n; i ++) fl ^= a[i];
    if(fl ^ b[1]) printf("No\n");
    else {
        printf("Yes\n");
        for(int i = 2; i <= n; i ++) printf("1%c", i ^ n ? ' ' : '\n');
    }
}
/*
void twu() {
    for(int i = 1; i <= n; i ++) a[i] ^= a[i - 1];
    for(int l = 1; l <= n; l ++) {
        for(int le, ri, mid, r = l - 1; r <= n; r ++) {
            le = a[l - 1];
            mid = a[r] ^ a[l - 1];
            ri = a[n] ^ a[r];
            if(((le ^ ri) == b[1]) && mid == b[2]) {

            }
            else if(((le ^ ri) == b[2]) && mid == b[1]) {

            }
        }
    }
    printf("No\n");
}*/

void Solve() {
    read(n, m);
    for(int i = 1; i <= n; i ++) read(a[i]);
    for(int i = 1; i <= m; i ++) read(b[i]);
    if(n == m) {
        if(a[1] == b[1]) printf("Yes\n\n");
        else printf("No\n");
        return;
    }
    if(tid <= 2 || (17 <= tid && tid <= 19)) {baobao(); return;}
    if(tid <= 3) {alll(); return;}
    //if(tid <= 6) {twu(); return;}
}

int main() {
    //freopen("night3.in", "r", stdin);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int t;
    read(tid, t);
    while(t --) Solve();
    return 0;
}
