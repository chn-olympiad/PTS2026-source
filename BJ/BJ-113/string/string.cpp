//string
#include <cstdio>
#include <cstring>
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
void writestr(const char s[]) {int p = 0; while (s[p] != '\0') pc(s[p++]);}

#define N 205
#define K 3005
int T, _, n, k, s[N], t[N];
int dp[K], pre[K];
int C(int x) {return x < 0 ? 0 : x * (x - 1) / 2;}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    T = read<int>(); _ = read<int>(); while (_--) {
        n = read<int>(); k = read<int>();
        for (int i = 1; i <= n; i++) {
            char op = gc(); while (op != '0' && op != '1') op = gc();
            s[i] = op ^ 48;
        }
        if (1 <= T && T <= 3) {
            // Special A
            bool flg = true;
            for (int len = n; len <= 15 && flg; len++) {
                for (int x = 0; x < (1 << len); x++) {
                    for (int i = 1; i <= len; i++) t[i] = ((x >> (i - 1)) & 1);
                    bool suc = false;
                    for (int i = 1; i <= len - n + 1; i++) {
                        bool suc_ = true;
                        for (int j = 1; j <= n; j++) {
                            if (t[i + j - 1] != s[j]) {
                                suc_ = false; break;
                            }
                        } if (suc_) {
                            suc = true; break;
                        }
                    } if (!suc) {continue;}
                    int cnt = 0;
                    for (int l = 1; l <= len; l++) {
                        for (int r = l; r <= len; r++) {
                            bool flg_ = (r - l + 1 < n);
                            for (int i = 1; i <= r - l + 1 && i <= n; i++) {
                                if (t[i + l - 1] != s[i]) {
                                    flg_ = (t[i + l - 1] < s[i]);
                                    break;
                                }
                            } cnt += (flg_);
                        }
                    } if (cnt == k) {
                        flg = false;
                        for (int i = 1; i <= len; i++) pc('0' + t[i]);
                        pc('\n'); break;
                    }
                }
            } if (flg) writestr("Impossible\n");
        } else if (4 <= T && T <= 6) {
            // Special B
            if (n == 1) {writestr("Impossible\n"); continue;}
            memset(dp, 0x3f, sizeof(dp)); memset(pre, 0, sizeof(pre));
            dp[0] = 0;
            for (int x = 2; C(x) - C(x - n + 1) <= k; x++) {
                int y = C(x) - C(x - n + 1);
                for (int i = y; i <= k; i++) {
                    if (dp[i] > dp[i - y] + x) {
                        dp[i] = dp[i - y] + x;
                        pre[i] = x;
                    }
                }
            } int mn = 0x3f3f3f3f, pr = 0;
            for (int x = n + 1; C(x) - C(x - n + 1) <= k; x++) {
                int y = C(x) - C(x - n + 1);
                if (mn > dp[k - y] + x) {
                    mn = dp[k - y] + x;
                    pr = x;
                }
            } if (mn == 0x3f3f3f3f) {writestr("Impossible\n"); continue;}
            for (int i = 1; i < pr; i++) pc('0');
            int xx = k - (C(pr) - C(pr - n + 1));
            while (xx) {
                pr = pre[xx];
                pc('1'); for (int i = 1; i < pr; i++) pc('0');
                xx -= C(pr) - C(pr - n + 1);
            } pc('\n');
        } else {
            writestr("Impossible\n");
        }
    }

    return fl();
}
/*

g++ string.cpp -o string.exe -O2 -std=c++14 -static -Wall -Wextra -Wconversion -Wshadow
time ./string.exe

*/
