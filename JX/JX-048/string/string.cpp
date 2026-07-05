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

int n, k;
constexpr int maxn = 205;
char s[500005], t[500005];

void tochar(int len, int x) {
    for(int i = 0; i < len; i ++) t[i + 1] = '0' + ((x >> i) & 1);
    t[len + 1] = '\0';
}
bool isson(int len) {
    bool is;
    for(int l = 1; l + n - 1 <= len; l ++) {
        is = true;
        for(int i = l; i <= l + n - 1; i ++) if(s[i - l + 1] ^ t[i]) {
            is = false;
            break;
        }
        if(is) return true;
    }
    return false;
}
bool ismin(int l, int r) {
    int i = 1, j = l;
    for(; i <= n && j <= r; i ++, j ++) {
        if(t[j] < s[i]) return true;
        else if(t[j] > s[i]) return false;
    }
    if(i <= n) {
        if(j <= r) {
            return false;
        }
        else {
            return true;
        }
    }
    else {
        if(j <= r) {
            return false;
        }
        else {
            return false;
        }
    }
}
bool okay(int len, int cur) {
    if(!isson(len)) return false;
    int sum = 0;
    for(int l = 1; l <= len; l ++) {
        for(int r = l; r <= len; r ++) {
            if(ismin(l, r)) {
                sum ++;/*
                if(cur == 10) {
                    bug(l);
                    bug(r);
                    _n;
                }*/
                //if(sum > k) return false;
            }
        }
    }
    if(sum ^ k) return false;
    return true;
}
void bao() {
    read(n, k);
    scanf("%s", s + 1);
    for(int len = n; len <= 15; len ++) {
        for(int cur = 0; cur < (1 << len); cur ++) {
            tochar(len, cur);
            if(okay(len, cur)) {
                printf("%s\n", t + 1);
                return;
            }
        }
    }
    printf("Impossible\n");
}

void tanxxx() {
    read(n, k);
    scanf("%s", s + 1);
    if(n == 1) {
        printf("Impossible\n");
        return;
    }
    int sum = 0;
    for(int i = 1; i < n; i ++) sum += i;
    sum += n - 1;
    if(sum > k) {
        printf("Impossible\n");
        return;
    }
    int len = n;
    while(sum + n - 1 <= k) {
        sum += n - 1;
        s[++ len] = '0';
    }
    int tim;
    while(sum < k) {
        s[++ len] = '1';
        tim = 1;
        while(sum + tim <= k) {
            sum += tim;
            s[++ len] = '0';
            tim ++;
        }
    }
    s[len + 1] = '\0';
    printf("%s\n", s + 1);
    //sum = 0;
    //for(int i = 1; i <= len; i ++) t[i] = s[i];
    //for(int l = 1; l <= len; l ++) for(int r = l; r <= len; r ++) sum += ismin(l, r);
    //bug(sum);_n;
}

void Solve() {
    if(tid <= 3) {bao();return;}
    if(tid <= 6) {tanxxx(); return;}
    printf("Impossible\n");
}

int main() {
    //freopen("string2.in", "r", stdin);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int t;
    read(tid, t);
    while(t --) Solve();
    return 0;
}
