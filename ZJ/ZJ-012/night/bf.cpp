#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int _, T, n, m, a[N], b[N], c[N << 2], XOR_ALL;
inline void solve() {
    scanf("%d%d", &n, &m);
    for(int i = 1; i <= n; i++) scanf("%d", &a[i]);
    for(int i = 1; i <= m; i++) scanf("%d", &b[i]);
    if(n <= 16) {
        for(int s = 0; s < 1 << n - m; s++) {
            int L = n, R = n * 2 - 1;
            for(int i = L; i <= R; i++) c[i] = a[i - L + 1];
            for(int i = 0; i < n - m; i++) {
                if(s >> i & 1) {
                    c[--L] = c[R] ^ c[R - 1], R -= 2;
                }
                else {
                    c[++R] = c[L] ^ c[L + 1], L += 2;
                }
            }
            auto chk = [&]() {
                for(int i = L; i <= R; i++) if(c[i] ^ b[i - L + 1]) return false;
                return true;
            };  
            if(chk()) {
                puts("Yes");
                for(int i = 0; i < n - m; i++) printf("%d ", (s >> i & 1) + 1);puts("");
                return ;
            }
        }
        puts("No"); return ;
    }
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("test.out", "w", stdout);
    scanf("%d%d", &_, &T);
    while(T--) {
        solve();
    }
    return 0;
}