#include<bits/stdc++.h>
using namespace std; 

namespace Main {

#define ld long double
#define all(x) begin(x), end(x)
#define rep(i, l, r) for(int i(l), END##i(r); i <= END##i; ++ i) 
#define per(i, r, l) for(int i(r), END##i(l); i >= END##i; -- i) 

template<class T>
inline void cmin(T& x, const T& y) { x = min(x, y); }
template<class T>
inline void cmax(T& x, const T& y) { x = max(x, y); }

const int N = 1010; 

int n, K; 
int a[N]; 

int m, b[N]; 
int cnt; 
bool legal() {
    cnt = 0; 
    bool exist = 0; 
    rep(l, 1, m) {
        int fg = 1; // 0:<, 1:=, 2:> 
        rep(r, l, m) {
            int i = r - l + 1; 
            if (i > n) {
                if (fg) fg = 2; 
            } else {
                if (fg == 1 && b[r] != a[i]) 
                    fg = b[r] < a[i] ? 0 : 2; 
            }
            if (i == n && fg == 1) 
                exist = 1; 
            else cnt += (fg <= 1);
            if (fg == 2) break; 
        }
    } 
    if (cnt != K || !exist) return 0; 
    return 1; 
}

namespace Sub1 {

signed main() {
    rep(len, 0, 15 - n) rep(lc, 0, len) {
        rep(mask, 0, (1 << len) - 1) {
            m = n + len; 
            rep(i, 1, lc) 
                b[i] = ((mask >> (i - 1)) & 1); 
            rep(i, lc + 1, lc + n) 
                b[i] = a[i - lc]; 
            rep(i, lc + n + 1, m) 
                b[i] = ((mask >> (i - lc - n - 1)) & 1); 
            if (legal()) {
                rep(i, 1, m) 
                    printf ("%d", b[i]); 
                puts(""); 
                return 0; 
            }
        } 
    } 
    puts("Impossible"); 
    return 0; 
}

} // namespace Sub1; 

namespace Sub2 {

int f[N]; 
bool g[5010]; 
vector<int>num; 
void dfs(int lst) {
    if (!lst || !g[lst]) return; 
    per(i, m, 1) if (lst >= f[i]) {
        if (g[lst - f[i]]) {
            num.emplace_back(i); 
            dfs(lst - f[i]); 
            return; 
        } 
    }
}
signed main() {
    for (m = 1; m <= 500; ++ m) {
        legal(); 
        f[m] = cnt; 
    }
    g[0] = 1; 
    int s = 0; 
    // rep (i, 1, m) {
    //     rep(j, 0, min(s, 2000 - f[i])) {
    //         assert(f[i] + j <= 2000); 
    //         g[f[i] + j] |= g[j]; 
    //     } 
    //     s = min(2000, s + f[i]); 
    // }
    dfs(K); 
    if (!num.size() || num[0] < n) {
        puts("Impossible"); 
        return 0; 
    } 
    int m = 0;
    for (int x : num) {
        m += x; 
        b[++ m] = 1; 
    } 
    -- m; 
    if (legal()) {
        rep(i, 1, m) 
            printf ("%d", b[i]); 
        puts(""); 
        return 0; 
    }
    puts("Impossible"); 
    return 0;
}

} // namespace Sub2; 

void ERoRain(int tstid) {
    {
        scanf ("%d%d", &n, &K); 
        static char str[N]; 
        scanf ("%s", str + 1); 
        rep(i, 1, n) 
            a[i] = str[i] - '0'; 
    } 
    // if (tstid >= 4 && tstid <= 6) {
    //     Sub2::main(); 
    //     return; 
    // }
    if (tstid <= 3) {
        Sub1::main(); 
        return; 
    } 
}

signed main() {
    ld start_time = clock(); 
    int tstid, T; 
    scanf ("%d%d", &tstid, &T); 
    while (T --) ERoRain(tstid); 
    fprintf (stderr, "Time : %Lfs\n", (clock() - start_time) / CLOCKS_PER_SEC); 
    return 0; 
}

} signed main() {
    freopen("string.in", "r", stdin); 
    freopen("string.out", "w", stdout); 
    Main::main(); 
    return 0; 
}