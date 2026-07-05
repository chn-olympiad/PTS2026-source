//industry
#include <cstdio>
#include <vector>
#include <algorithm>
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

#define N 100005
int T, n, q, hd[N], vl[N << 1], nx[N << 1], cnt_edge = 1;
void add_edge(int u, int v) {
    vl[++cnt_edge] = v;
    nx[cnt_edge] = hd[u];
    hd[u] = cnt_edge;
}
int fa[N], mxdep[N], rk[N];
vector<int> ind[N];
struct node {
    int i;
    vector<int> vc;
    node () {}
    node (int i, vector<int> vc): i(i), vc(vc) {}
    friend bool operator < (node a, node b) {
        for (int i = 0; i < (int)a.vc.size() && i < (int)b.vc.size(); i++) {
            if (a.vc[i] != b.vc[i]) return a.vc[i] < b.vc[i];
        } return (int)a.vc.size() > (int)b.vc.size();
    }
    friend bool operator > (node a, node b) {return b < a;}
    friend bool operator == (node a, node b) {return !(a < b || b < a);}
};
node nd[N];
int cnt = 0;
void dfs(int u, int f) {
    mxdep[u] = 1; fa[u] = f;
    for (int i = hd[u]; i; i = nx[i]) {
        int v = vl[i];
        if (v == f) continue;
        dfs(v, u); mxdep[u] = max_(mxdep[u], mxdep[v] + 1);
    } ind[mxdep[u]].push_back(u);
}
/* segment tree start */
#define ls (pos << 1)
#define rs (pos << 1 | 1)
int tr[N << 2], tag[N << 2];
void pushup(int pos) {tr[pos] = tr[ls] + tr[rs];}
void addtag(int pos, int l, int r, int d) {
    tr[pos] += d * (r - l + 1); tag[pos] += d;
}
void pushdown(int pos, int l, int r) {
    int mid = (l + r) >> 1;
    addtag(ls, l, mid, tag[pos]); addtag(rs, mid + 1, r, tag[pos]);
    tag[pos] = 0;
}
void update_(int pos, int l, int r, int x, int y, int d) {
    if (x <= l && r <= y) return addtag(pos, l, r, d);
    int mid = (l + r) >> 1; pushdown(pos, l, r);
    if (mid >= x) update_(ls, l, mid, x, y, d);
    if (mid < y)  update_(rs, mid + 1, r, x, y, d);
    pushup(pos);
}
int query_(int pos, int l, int r, int x, int y) {
    if (x <= l && r <= y) return tr[pos];
    int mid = (l + r) >> 1, ans = 0; pushdown(pos, l, r);
    if (mid >= x) ans += query_(ls, l, mid, x, y);
    if (mid < y)  ans += query_(rs, mid + 1, r, x, y);
    return ans;
}
#undef ls
#undef rs
/* segment tree end   */
int dfn[N], dep[N], siz[N], son[N], tp[N], cnt_ = 0;
void dfs1(int u, int f) {
    fa[u] = f; dep[u] = dep[f] + 1; siz[u] = 1; son[u] = 0;
    for (int i = hd[u]; i; i = nx[i]) {
        int v = vl[i];
        if (v == f) continue;
        dfs1(v, u); siz[u] += siz[v];
        if (siz[v] > siz[son[u]]) son[u] = v;
    }
}
void dfs2(int u, int top_) {
    dfn[u] = ++cnt; tp[u] = top_;
    if (son[u]) dfs2(son[u], top_);
    for (int i = hd[u]; i; i = nx[i]) {
        int v = vl[i];
        if (v == fa[u] || v == son[u]) continue;
        dfs2(v, v);
    }
}
void update_chain(int x, int y, int d) {
    while (tp[x] != tp[y]) {
        if (dep[tp[x]] < dep[tp[y]]) {int tt = x; x = y; y = tt;}
        update_(1, 1, n, dfn[tp[x]], dfn[x], d);
        x = fa[tp[x]];
    } if (dep[x] > dep[y]) {int tt = x; x = y; y = tt;}
    update_(1, 1, n, dfn[x], dfn[y], d);
}
int query_chain(int x, int y) {
    int ans = 0;
    while (tp[x] != tp[y]) {
        if (dep[tp[x]] < dep[tp[y]]) {int tt = x; x = y; y = tt;}
        ans += query_(1, 1, n, dfn[tp[x]], dfn[x]);
        x = fa[tp[x]];
    } if (dep[x] > dep[y]) {int tt = x; x = y; y = tt;}
    ans += query_(1, 1, n, dfn[x], dfn[y]);
    return ans;
}
int deg[N];
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    T = read<int>(); n = read<int>();
    for (int i = 1; i < n; i++) {
        int x, y; x = read<int>(); y = read<int>();
        add_edge(x, y); add_edge(y, x);
        deg[x]++; deg[y]++;
    } dfs1(1, 0); dfs2(1, 1);
    int yy = 0;
    for (int i = 1; i <= n; i++) {
        if (deg[i] == n - 1) {
            yy = i; break;
        }
    }
    q = read<int>(); while (q--) {
        int s, t, op, op_, r;
        s = read<int>(); t = read<int>(); op = read<int>(); op_ = read<int>(); r = read<int>();
        if (T == 2) {
            // r = 1
            if (op == 0) update_chain(s, s, 1);
            else update_chain(s, t, 1);
            int ans = 0;
            if (op_ == 0) ans = query_chain(t, t);
            else ans = query_chain(s, t);
            writeln(ans);
            if (op == 0) update_chain(s, s, -1);
            else update_chain(s, t, -1);
        }
        if (3 <= T && T <= 11) {
            // op = op_ = 0
            for (int i = 1; i <= n; i++) vector<int>().swap(ind[i]);
            dfs(s, 0); int sum = n;
            for (int d = 1; d <= n; d++) {
                cnt = 0; sum -= (int)ind[d].size();
                for (int i = 0; i < (int)ind[d].size(); i++) {
                    int u = ind[d][i];
                    vector<int> vc;
                    for (int j = hd[u]; j; j = nx[j]) {
                        int v = vl[j];
                        if (v == fa[u]) continue;
                        vc.push_back(rk[v]);
                    } sort(vc.begin(), vc.end());
                    nd[++cnt] = node(u, vc);
                }
                sort(nd + 1, nd + cnt + 1); int p = 1;
                for (int i = 1; i <= cnt; i++) {
                    int xx = 1 + sum;
                    while (nd[p] < nd[i]) p++;
                    xx += p - 1;
                    rk[nd[i].i] = xx;
                }
            } writeln((int)(rk[t] <= r));
            //for (int i = 1; i <= n; i++) write(rk[i], " \n"[i == n]);
        }
        if (T == 1) {
            // flower graph
            if (op == 0 && op_ == 0) {
                if (s != yy) {
                    if (t == s) writeln((int)(1 <= r));
                    else if (t == yy) writeln((int)(2 <= r));
                    else writeln((int)(3 <= r));
                } else {
                    if (t == s) writeln((int)(1 <= r));
                    else writeln((int)(2 <= r));
                }
            } else if (op == 0 && op_ == 1) {
                if (s != yy) {
                    if (t == s) writeln((int)(1 <= r));
                    else if (t == yy) writeln((int)(1 <= r) + (int)(2 <= r));
                    else writeln((int)(1 <= r) + (int)(2 <= r) + (int)(3 <= r));
                } else {
                    if (t == s) writeln((int)(1 <= r));
                    else writeln((int)(1 <= r) + (int)(2 <= r));
                }
            } else if (op == 1 && op_ == 0) {
                if (t != yy) {
                    if (s == t) writeln((int)(1 <= r));
                    else if (s == yy) writeln((int)(1 <= r) + (int)(2 <= r));
                    else writeln((int)(1 <= r) + (int)(2 <= r) + (int)(3 <= r));
                } else {
                    if (t == s) writeln((int)(1 <= r));
                    else writeln((int)(1 <= r) + (int)(2 <= r));
                }
            } else if (op == 1 && op_ == 1) {
                if (s == yy) {
                    if (t == s) writeln((int)(1 <= r));
                    else writeln((int)(1 <= r) * 2 + (int)(2 <= r) * 2);
                } else if (t == yy) {
                    writeln((int)(1 <= r) * 2 + (int)(2 <= r) * 2);
                } else if (s == t) {
                    writeln((int)(1 <= r));
                } else {
                    writeln((int)(1 <= r) * 3 + (int)(2 <= r) * 4 + (int)(3 <= r) * 2);
                }
            }
        }
    }

    return fl();
}
/*

g++ industry.cpp -o industry.exe -O2 -std=gnu++14 -static -Wall -Wextra -Wconversion -Wshadow
time ./industry.exe

*/
