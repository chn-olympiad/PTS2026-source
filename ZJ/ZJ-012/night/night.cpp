#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int _, T, n, m, a[N], b[N], c[N << 2], XOR_ALL, s[N];
inline bool chk(vector<int> vc) {
    int n = vc.size();
    for(int i = 0; i < n; i++) c[i + 1] = vc[i];
    for(int i = 1; i <= n; i++) s[i] = s[i - 1] ^ c[i];
    // for(int i = 1; i <= n; i++) printf("%d ", c[i]);puts("");
    for(int i = 1, ct = 0; ct <= n / 3; i++) {
        if(i % 3 == 0) continue ;
        ct++;
        for(int j = 3; j <= n; j += 3) {
            // cerr << "test " << i << ' ' << j << '\n';
            int x0 = 0, x1 = 0;
            int R = j, L = R - i + 1;
            // cerr << L << ' ' << R << '\n';
            if(L > 0) {
                x0 = s[R] ^ s[L - 1];
            }
            else {
                L += n;
                x0 = s[R] ^ s[n] ^ s[L - 1];
            }
            if(x0 == b[1]) return true;
            R = n - R + 1, L = n - L + 1, swap(L, R);
            cerr << L << ' ' << R << '\n';
            if(R <= n) {
                x1 = s[R] ^ s[L - 1];
            }
            else {
                R -= n;
                x1 = s[R] ^ s[L - 1] ^ s[n];
            }
            if(x1 == b[2]) return true;
        }
    }
    return false;
}
inline void solve() {
    scanf("%d%d", &n, &m);
    XOR_ALL = 0;
    for(int i = 1; i <= n; i++) scanf("%d", &a[i]), XOR_ALL ^= a[i];
    for(int i = 1; i <= m; i++) scanf("%d", &b[i]), XOR_ALL ^= b[i];
    if(XOR_ALL) {
        // cerr << "test\n";
        puts("No"); return ;
    }
    if(m == 1) {
        puts("Yes");
        for(int i = 1; i < n; i++) printf("%d ", 1);puts(""); return ;
    }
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
    if(m == 2 && n >= 3) {
        int ct = n - n / 3 * 3;
        for(int s = 0; s < 1 << ct; s++) {
            vector<int> a(n);
            for(int i = 0; i < n; i++) a[i] = ::a[i + 1];
            for(int i = 0; i < ct; i++) {
                if(s >> i & 1) {
                    int x = a.back() ^ (*prev(prev(a.end())));
                    a.pop_back(), a.pop_back();
                    a.insert(a.begin(), x);
                }
                else {
                    int x = a[0] ^ a[1];
                    a.erase(a.begin()), a.erase(a.begin());
                    a.emplace_back(x);
                }
            }
            if(chk(a)) {
                puts("Yes");
                for(int i = 1; i <= n - m; i++) printf("%d ", 1);puts(""); return ;
            }
        }
        puts("No"); return ;
    }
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
    puts("No");
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%d%d", &_, &T);
    while(T--) {
        solve();
    }
    return 0;
}