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

const int N = 260; 

int n, m, len; 
int a[N], b[N]; 
int ans[N]; 

bool precheck() {
    int s = 0; 
    rep(i, 1, n) s ^= a[i]; 
    rep(i, 1, m) s ^= b[i]; 
    if (s) return 0; 
    unordered_set<int>apl; 
    rep(i, 1, m) 
        apl.emplace(b[i]); 
    rep(i, 2 * (n - m) + 1, n - 2 * (n - m)) 
        if (apl.find(a[i]) == apl.end()) return 0; 
    return 1; 
}
bool prefound() {
    if (!len) {
        bool flag = 1;
        rep(i, 1, n) 
            if (a[i] ^ b[i]) 
                flag = 0; 
        puts(flag ? "Yes" : "No"); 
        if (flag) puts(""); 
        return 1; 
    } 
    if (m == 1) {
        puts("Yes"); 
        rep(i, 1, n - m) 
            printf ("1 "); 
        puts(""); 
        return 1; 
    } 
    return 0; 
}

namespace Sub1 {

bool check() {
    return len <= 16; 
}

bool legal() {
    deque<int>qu; 
    rep(i, 1, n) 
        qu.emplace_back(a[i]); 
    rep(i, 1, len) {
        int u = 0, v = 0; 
        if (ans[i] == 1) {
            u = qu.front(); qu.pop_front(); 
            v = qu.front(); qu.pop_front(); 
            qu.emplace_back(u ^ v); 
        } else {
            u = qu.back(); qu.pop_back(); 
            v = qu.back(); qu.pop_back(); 
            qu.emplace_front(u ^ v); 
        }
    }
    rep(i, 1, m) {
        if (qu.front() ^ b[i]) 
            return 0;
        qu.pop_front(); 
    } 
    return 1; 
}

signed main() {
    rep(mask, 0, (1 << len) - 1) {
        rep(i, 0, len - 1) 
            ans[i + 1] = ((mask >> i) & 1) + 1; 
        if (legal()) {
            puts("Yes"); 
            rep(i, 1, len) 
                printf ("%d ", ans[i]); 
            puts(""); 
            return 0;
        }
    }
    puts("No"); 
    return 0; 
}

}

void ERoRain() {
    scanf ("%d%d", &n, &m); 
    len = n - m; 
    rep(i, 1, n) scanf ("%d", a + i); 
    rep(i, 1, m) scanf ("%d", b + i); 
    if (!precheck()) {
        puts("No"); 
        return; 
    } 
    if (prefound()) 
        return; 
    if (Sub1::check()) {
        Sub1::main(); 
        return; 
    } 
    puts("Yes"); 
    rep(i, 1, len) 
        printf ("1 "); 
    puts(""); 
}

signed main() {
    ld start_time = clock(); 
    int T; scanf ("%*d%d", &T); 
    while (T --) ERoRain(); 
    fprintf (stderr, "Time : %Lfs\n", (clock() - start_time) / CLOCKS_PER_SEC); 
    return 0; 
}

} signed main() {
    freopen("night.in", "r", stdin); 
    freopen("night.out", "w", stdout); 

    Main::main(); 
    return 0; 
}