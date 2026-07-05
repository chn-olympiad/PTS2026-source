#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

#define pbk push_back

void init(int c, int t);
vector<int> perm(int n);
int query(int l, int r); 

const int maxn = 3e4 + 5;
int C, N, cL, cR, cur;  
vector<int> ans; 

struct SegmentTree // minimum
{
    #define ls (p << 1)
    #define rs (ls | 1)
    int val[maxn << 2]; 
    inline void update(int p) { val[p] = min(val[ls], val[rs]); }
    inline void build(int p, int l, int r) 
    {
        if (l == r) { return void(val[p] = l); }
        int mid = l + r >> 1; build(ls, l, mid); build(rs, mid + 1, r); update(p);
    }
    inline void mark(int p, int l, int r, int x) // mark a place
    {
        // cerr << "Mark" << p << ' ' << l << ' ' << r << ' ' << x << endl;
        if (l == r) { return void(val[p] = N); }
        int mid = l + r >> 1; if (x <= mid) { mark(ls, l, mid, x); } else { mark(rs, mid + 1, r, x); } update(p);
    }
    inline int find(int p, int l, int r, int L, int R) // find space place 
    {
        // cerr << "Find " << p << ' ' << l << ' ' << r << ' ' << L << ' ' << R << endl;
        if (l > R || r < L) { return N; } if (l >= L && r <= R) { return val[p]; }
        int mid = l + r >> 1; return min(find(ls, l, mid, L, R), find(rs, mid + 1, r, L, R)); 
    }
} T;

void init(int c, int t) { return void(); C = c; }
inline int getZerosPosition()
{
    if (C == 9 || C == 10) { return 0; } // special nature A
    int l = 0, r = N - 1, mid, k, res = N - 1;
    while (l <= r) { mid = l + r >> 1; k = query(l, mid); if (k) { r = mid - 1; res = mid; } else { l = mid + 1; } }
    return res;
}
inline void extendL()
{
    int l = 0, r = cL - 1, mid, k, res = cL - 1;
    while (l <= r) { mid = l + r >> 1; k = query(mid, cR); if (k > cur + 1) { l = mid + 1; res = mid; } else { r = mid - 1; } }
    ans[res] = (++cur); T.mark(1, 0, N - 1, res); cL = res; k = query(cL, cR);
    while (cur < k - 1) { res = T.find(1, 0, N - 1, cL, cR); ans[res] = (++cur); T.mark(1, 0, N - 1, res); }
}
inline void extendR()
{
    int l = cR + 1, r = N - 1, mid, k, res = N - 1;
    while (l <= r) { mid = l + r >> 1; k = query(cL, mid); if (k > cur + 1) { r = mid - 1; res = mid; } else { l = mid + 1; } }
    ans[res] = (++cur); T.mark(1, 0, N - 1, res); cR = res; k = query(cL, cR);
    while (cur < k - 1) { res = T.find(1, 0, N - 1, cL, cR); ans[res] = (++cur); T.mark(1, 0, N - 1, res); }
}
inline void extend()
{
    if (cL == 0) { return void(extendR()); } if (cR == N - 1) { return void(extendL()); } 
    int k = query(cL, N - 1); if (k > cur + 1) { extendR(); } else { extendL(); }
}

vector<int> perm(int n) // main
{
    N = n; n--; ans.clear(); ans.resize(N); T.build(1, 0, n);
    cL = cR = getZerosPosition(); ans[cL] = cur = 0; T.mark(1, 0, n, cL);
    while (cL > 0 || cR < n) { extend(); /* cerr << "Running " << cL << ' ' << cR << endl; */ }
    // for (int x : ans) cerr << x << ' '; cerr << endl;
    return ans;
}