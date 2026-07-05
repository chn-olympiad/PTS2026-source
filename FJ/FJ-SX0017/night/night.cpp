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
const int N = 310;
int n, m, a[N], b[N];
int now[N * 3], f[N];
bool check(int l, int r){
    for(int i = 1; i <= m; ++i)
        if(now[i + l - 1] != b[i]) return 0;
    return 1;
}
mt19937 rng(20260307);
bool dfs(int x, int l, int r);
bool calc(int x, int l, int r){
    if(f[x]){
        int t1 = now[r], t2 = now[r - 1];
        now[l - 1] = t1 ^ t2;
        if(dfs(x - 1, l - 1, r - 2)) return 1;
        now[r - 1] = t2, now[r] = t1;
    }
    else{
        int t1 = now[l], t2 = now[l + 1];
        now[r + 1] = t1 ^ t2;
        if(dfs(x - 1, l + 2, r + 1)) return 1;
        now[l + 1] = t2, now[l] = t1;
    }
    return 0;
}
bool dfs(int x, int l, int r){
    // for(int i = l; i <= r; ++i)
    //     cout << now[i] << " \n"[i == r];
    if(x == m){
        if(check(l, r)){
            puts("Yes");
            for(int i = n; i > m; --i)
                cout << f[i] + 1 << ' ';
            cout << '\n';
            return 1;
        }
        return 0;
    }
    f[x] = rng() & 1;
    if(calc(x, l, r)) return 1;
    f[x] ^= 1;
    if(calc(x, l, r)) return 1;
    return 0;
}
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int caseidd = read(), casecnt = read();
    while(casecnt --){
        n = read(), m = read();
        int sa = 0, sb = 0;
        for(int i = 1; i <= n; ++i){
            now[i + n] = a[i] = read();
            sa ^= a[i];
        }
        for(int i = 1; i <= m; ++i){
            b[i] = read();
            sb ^= b[i];
        }
        if(sa != sb){
            puts("No");
            continue;
        }
        if(!dfs(n, n + 1, 2 * n)) puts("No");
    }
    return 0;
}
/*
g++ night.cpp -o night -O2 -std=c++14 -Wall -Wextra && ./night
*/