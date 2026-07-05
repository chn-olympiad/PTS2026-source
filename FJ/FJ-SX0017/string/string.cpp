#include<bits/stdc++.h>
#define LL long long
using namespace std;
inline int read(){
    int x = 0, ff = 1;
    char c = getchar();
    while(!isdigit(c) && c != '-') c = getchar();
    if(c == '-') c = getchar(), ff = -1;
    while(isdigit(c)) x = x * 10 + c - '0', c = getchar();
    return x * ff;
}
const int N = 210, M = 3100;
int n, m, cnt1;
char s[N], t[N];
int ans = 16;
char anss[N];
int sa[N], rk[N], ht[N], lcp[N];
void check(int x){
    t[x + 1] = '\0';
    int res = 0, flg = 0;
    for(int i = 1; i <= x; ++i){
        lcp[i] = 0;
        while(t[i + lcp[i]] == s[1 + lcp[i]]) ++lcp[i];
        res += lcp[i];
        if(lcp[i] == n) flg = 1;
    }
    if(flg && res == m) ans = x, anss = t;
}
void dfs(int x){
    if(x >= ans) return;
    check(x);
    t[x] = '0';
    dfs(x + 1);
    t[x] = '1';
    dfs(x + 1);
}
int main(){
    freopen("string1.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int caseidd = read(), casecnt = read();
    while(casecnt --){
        n = read(), m = read();
        scanf("%s", s + 1);
        // if(caseidd >= 4 && caseidd <= 12){
        //     init();
        //     T.dfs();
        //     int p = 0;
        //     while(s[p + 1] == '0') ++p;
        //     for(int )
        //     for(int i = n; i <= n * m; ++i){
        //         f[i][j][0] = min(f[i])
        //     }
        //     continue;
        // }
        // else{
        ans = 16;
        dfs(1);
        if(ans == 16) puts("Impossible");
        else printf("%s\n", anss);
        // }
    }
    return 0;
}
/*
g++ string.cpp -o string -O2 -std=c++14 -Wall -Wextra && ./string
*/