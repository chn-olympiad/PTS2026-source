//perm
#include "perm.h"
#include <cstring>
using namespace std;

//#define DEBUG

/*#ifndef DEBUG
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
void write(T x, char c) {write(x); pc(c);}*/
template <typename T>
T min_(T x, T y) {return x < y ? x : y;}
template <typename T>
T max_(T x, T y) {return x < y ? y : x;}

#define N 30005
int T;
void init(int c, int t) {T = c;}
/* segment tree start */
#define ls (pos << 1)
#define rs (pos << 1 | 1)
int tr[N << 2];
void pushup(int pos) {tr[pos] = tr[ls] + tr[rs];}
void update_(int pos, int l, int r, int x) {
    if (l == r) return void(tr[pos] = 1);
    int mid = (l + r) >> 1;
    if (mid >= x) update_(ls, l, mid, x);
    else update_(rs, mid + 1, r, x);
    pushup(pos);
}
int query_(int pos, int l, int r, int x, int y) {
    if (x <= l && r <= y) {
        if (tr[pos] == r - l + 1) return -1;
        if (l == r) return l;
        int mid = (l + r) >> 1;
        if (tr[ls] < mid - l + 1) return query_(ls, l, mid, x, y);
        return query_(rs, mid + 1, r, x, y);
    } int mid = (l + r) >> 1;
    if (mid >= x) {
        int ans = query_(ls, l, mid, x, y);
        if (ans != -1) return ans;
    }
    if (mid < y) {
        int ans = query_(rs, mid + 1, r, x, y);
        if (ans != -1) return ans;
    } return -1;
}
#undef ls
#undef rs
/* segment tree end   */
int p[N], pos[N];
int cnt_query = 0;
int Query(int l, int r) {
    cnt_query++; return query(l, r);
}
int a[N];
std::vector<int> perm(int n) {
    cnt_query = 0;
    memset(p, 0, sizeof(p));
    memset(pos, 0, sizeof(pos));
    memset(tr, 0, sizeof(tr));
    if (9 <= T && T <= 10) {
        // Special A
        // p[0] = 0
        for (int i = 0; i < n; i++) a[i] = Query(0, i);
        p[0] = 0; pos[0] = 0; update_(1, 0, n - 1, 0);
        for (int i = 1; i < n; i++) if (a[i] > a[i - 1]) {
            pos[a[i - 1]] = i; p[i] = a[i - 1];
            update_(1, 0, n - 1, i);
            for (int j = a[i - 1] + 1; j < a[i]; j++) {
                pos[j] = query_(1, 0, n - 1, 0, i); p[pos[j]] = j;
                update_(1, 0, n - 1, pos[j]);
            }
        } vector<int> vc;
        for (int i = 0; i < n; i++) vc.push_back(p[i]);
        return vc;
    }
    if (11 <= T && T <= 12) {
        // Special B
        // p first decrease, then increase
        // find 0
        int L = 0, R = n - 1, mid, ans = -1;
        while (L <= R) {
            mid = (L + R) >> 1;
            if (Query(0, mid) > 0) ans = mid, R = mid - 1;
            else L = mid + 1;
        } p[ans] = 0; pos[0] = ans;
        update_(1, 0, n - 1, pos[0]);
        // find 1 ~ n - 1
        int mn = pos[0], mx = pos[0];
        for (int x = 1; x < n; x++) {
            if (mn == 0) {
                ++mx; p[mx] = x; pos[x] = mx;
                update_(1, 0, n - 1, pos[x]);
            } else if (mx == n - 1) {
                --mn; p[mn] = x; pos[x] = mn;
                update_(1, 0, n - 1, pos[x]);
            } else {
                if (Query(mn - 1, mx) > x) {
                    --mn; p[mn] = x; pos[x] = mn;
                } else {
                    ++mx; p[mx] = x; pos[x] = mx;
                } update_(1, 0, n - 1, pos[x]);
            }
        } vector<int> vc;
        for (int i = 0; i < n; i++) vc.push_back(p[i]);
        return vc;
    }
    // find 0
    int L = 0, R = n - 1, mid, ans = -1;
    while (L <= R) {
        mid = (L + R) >> 1;
        if (Query(0, mid) > 0) ans = mid, R = mid - 1;
        else L = mid + 1;
    } p[ans] = 0; pos[0] = ans;
    update_(1, 0, n - 1, pos[0]);
    // find 1 ~ n - 1
    int mn = pos[0], mx = pos[0];
    for (int x = 1; x < n; x++) {
        // find x
        int xx = Query(mn, mx);
        if (xx > x) {
            // x is in [mn, mx]
            pos[x] = query_(1, 0, n - 1, mn, mx);
            p[pos[x]] = x; update_(1, 0, n - 1, pos[x]);
            continue;
        }
        // x is in [0, mn) or (mx, n - 1]
        xx = Query(0, mx);
        if (xx > x) {
            // x is in [0, mn)
            L = 0, R = mn - 1, ans = -1;
            while (L <= R) {
                mid = (L + R) >> 1;
                if (Query(mid, mx) > x) ans = mid, L = mid + 1;
                else R = mid - 1;
            } pos[x] = ans; p[ans] = x;
            mn = pos[x];
        } else {
            // x is in (mx, n - 1]
            L = mx + 1, R = n - 1, ans = -1;
            while (L <= R) {
                mid = (L + R) >> 1;
                if (Query(mn, mid) > x) ans = mid, R = mid - 1;
                else L = mid + 1;
            } pos[x] = ans; p[ans] = x;
            mx = pos[x];
        } update_(1, 0, n - 1, pos[x]);
    } vector<int> vc;
    for (int i = 0; i <= n - 1; i++) vc.push_back(p[i]);
    return vc;
}
/*

g++ grader.cpp perm.cpp -o perm.exe -O2 -std=gnu++14 -static -Wall -Wextra -Wconversion -Wshadow
time ./perm.exe < perm.in

*/
