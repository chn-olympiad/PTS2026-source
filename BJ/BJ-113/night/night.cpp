//night
#include <cstdio>
using namespace std;

//#define DEBUG

#ifndef DEBUG
char buf[1 << 21], *p1 = buf, *p2 = buf, buf_[1 << 21], *pp = buf_;
#define gc() ((p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 21, stdin), p1 == p2)) ? EOF : *p1++)
#define pc(c) (((pp - buf_ == (1 << 21)) ? (fwrite(buf_, 1, 1 << 21, stdout), pp = buf_) : pp), *pp++ = (c))
#define fl() (fwrite(buf_, 1, pp - buf_, stdout), pp = buf_, 0)
#else
#define gc() getchar()
#define pc(c) putchar(c)
#define fl() 0
#endif // DEBUG
template <typename T>
T read() {T x = 0; int f = 1; char c = gc(); while (c < '0' || c > '9') {if (c == '-') f = -1; c = gc();} while (c >= '0' && c <= '9') {x = (x << 1) + (x << 3) + (c ^ 48); c = gc();} return x * f;}
template <typename T>
void write(T x) {if (x < 0) {pc('-'); x = -x;} if (x > 9) write(x / 10); pc('0' + x % 10);}
template <typename T>
void writeln(T x) {write(x); pc('\n');}
template <typename T>
void write(T x, char c) {write(x); pc(c);}
template <typename T>
T min_(T x, T y) {return x < y ? x : y;}
template <typename T>
T max_(T x, T y) {return x < y ? y : x;}

#define N 255
int T, _, n, m, a[N], b[N], c[N << 2];
int res[N], num = 0;
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    T = read<int>(); _ = read<int>(); while (_--) {
        n = read<int>(); m = read<int>();
        for (int i = 1; i <= n; i++) a[i] = read<int>();
        for (int i = 1; i <= m; i++) b[i] = read<int>();
        if (1 <= T && T <= 2) {
            // small data
            bool flg = true;
            for (int x = 0; x < (1 << (n - m)); x++) {
                for (int i = 1; i <= n; i++) c[n + i] = a[i];
                int l = n + 1, r = 2 * n;
                for (int i = 0; i < n - m; i++) {
                    if ((x >> i) & 1) {
                        // right -> left
                        c[--l] = c[r] ^ c[r - 1]; r -= 2;
                    } else {
                        // left -> right
                        c[++r] = c[l] ^ c[l + 1]; l += 2;
                    }
                }
                bool flg_ = true;
                for (int i = 1; i <= m; i++) {
                    if (c[l + i - 1] != b[i]) {
                        flg_ = false; break;
                    }
                } if (flg_) {
                    flg = false;
                    pc('Y'), pc('e'), pc('s'), pc('\n');
                    for (int i = 0; i < n - m; i++) write(1 + ((x >> i) & 1), ' ');
                    pc('\n');
                    break;
                }
            } if (flg) pc('N'), pc('o'), pc('\n');
        } else if (T == 3) {
            // m = 1
            int ans = 0;
            for (int i = 1; i <= n; i++) ans ^= a[i];
            if (ans == b[1]) {
                pc('Y'), pc('e'), pc('s'), pc('\n');
                for (int i = 1; i < n; i++) write(1, ' ');
                pc('\n');
            } else {
                pc('N'), pc('o'), pc('\n');
            }
        } else if (7 <= T && T <= 11) {
            // Special B
            if ((n - m) % 3) {pc('N'), pc('o'), pc('\n'); continue;}
            int ans = 0, ans_ = 0;
            for (int i = 1; i <= n; i++) ans ^= a[i];
            for (int i = 1; i <= m; i++) ans_ ^= b[i];
            if (ans != ans_) {pc('N'), pc('o'), pc('\n'); continue;}
            bool suc = false;
            for (int x = 3; x <= m; x++) {
                if (a[x] != b[x]) break;
                int xx = 0, p = x; num = 0;
                bool flg = true;
                for (int j = x + 1; j <= m; j++) {
                    int p_ = p;
                    while (p < n && (xx != b[j] || (xx == b[j] && ((p - p_) % 3 != 1 || p == p_ + 1)))) xx ^= a[++p];
                    if (xx != b[j] || (xx == b[j] && ((p - p_) % 3 != 1 || p == p_ + 1))) {
                        flg = false; break;
                    } res[++num] = p - p_; xx = 0;
                } if (!flg) continue;
                suc = true;
                int p_ = p - res[num];
                res[num] = n - p_;
                pc('Y'), pc('e'), pc('s'), pc('\n');
                for (int i = num; i >= 1; i--) {
                    if (res[i] & 1) {
                        write(2, ' '); write(2, ' '); write(1, ' ');
                        res[i] -= 3;
                    }
                    for (int j = 1; j <= res[i] / 2; j++) write(2, ' ');
                    res[i] /= 2;
                }
                for (int i = 1; i <= num; i++) {
                    int yy = 0;
                    while (res[i] > 1) {
                        if (res[i] & 1) {
                            if (yy == 0) write(1, ' '), write(1, ' '), write(2, ' ');
                            else write(2, ' '), write(2, ' '), write(1, ' ');
                            res[i] -= 3;
                        }
                        for (int j = 1; j <= res[i] / 2; j++) {
                            if (yy == 0) write(1, ' ');
                            else write(2, ' ');
                        } res[i] /= 2;
                        yy ^= 1;
                    }
                } pc('\n');
                break;
            } if (!suc) pc('N'), pc('o'), pc('\n');
        } else {
            pc('N'), pc('o'), pc('\n');
        }
    }

    return fl();
}
/*

g++ night.cpp -o night.exe -O2 -std=c++14 -static -Wall -Wextra -Wconversion -Wshadow
time ./night.exe

*/
