//starmap
#include "starmap.h"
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

#define N 505
int T, g[N][N], d[N];
bool vis[N];
void init(int c, int t) {T = c;}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if (5 <= T && T <= 7) {
        // k = 3
        memset(g, 0, sizeof(g)); memset(d, 0, sizeof(d));
        memset(vis, false, sizeof(vis));
        for (int i = 0; i < m; i++) {
            g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
            d[u[i]]++; d[v[i]]++;
        } int ans = 0;
        for (int i = 1; i <= n; i++) {
            ans += d[i] + (n - 1 - d[i]) / 2 * 2;
        } report(ans / 2);
        for (int x = 1; x <= n; x++) {
            int id = 0;
            for (int i = 1; i <= n; i++) if (!vis[i]) {
                if ((d[i] & 1) == ((n - x) & 1)) {
                    id = i; break;
                }
            } if (id == 0) {
                for (int i = 1; i <= n; i++) if (!vis[i]) {
                    id = i; break;
                }
            } int i = id; vis[i] = true;
            int xx = 0, yy = 0;
            for (int j = 1; j <= n; j++) if (!vis[j] && !g[i][j]) {
                if (!xx) xx = j;
                else {
                    yy = j;
                    vector<int> vc;
                    vc.push_back(i); vc.push_back(xx); vc.push_back(yy);
                    invert(vc);
                    g[i][xx] ^= 1; g[i][yy] ^= 1; g[xx][yy] ^= 1;
                    g[xx][i] ^= 1; g[yy][i] ^= 1; g[yy][xx] ^= 1;
                    xx = yy = 0;
                }
            }
            for (int j = 1; j <= n; j++) if (!vis[j] && g[i][j]) {
                d[j]--;
            }
        } return;
    }
    memset(g, 0, sizeof(g)); memset(d, 0, sizeof(d));
    memset(vis, false, sizeof(vis));
    for (int i = 0; i < m; i++) {
        g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
        d[u[i]]++; d[v[i]]++;
    } int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (k & 1) ans += d[i] + (n - 1 - d[i]) / 2 * 2;
        else ans += n - 1;
    } report(ans / 2);
}
/*

g++ grader_.cpp starmap.cpp -o starmap.exe -O2 -std=gnu++14 -static -Wall -Wextra -Wconversion -Wshadow
time ./starmap.exe < starmap.in

*/
