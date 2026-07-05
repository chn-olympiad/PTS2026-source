#include "perm.h"
#include <bits/stdc++.h>
#define For(i, a, b) for (int i = (a); i <= (b); i ++)
#define foR(i, a, b) for (int i = (a); i >= (b); i --)
using namespace std;
int nn, cc;
int a[11][11];
int bb[11], aa[30005], getloc[30005];
bool usee[11], usss[30005];
vector <int> ans;
vector <pair <int, int> > fff;
bool ff, occ[11];
void init(int c, int t) {
    cc = c;
    return;
}
int get_mex (int x, int y) {
    For (i, 0, nn) occ[i] = 0;
    For (i, x, y) occ[bb[i] - 1] = 1;
    For (i, 0, nn - 1) if (!occ[i]) return i;
    return nn;
}
void check () {
    if (ff) return;
    For (i, 1, nn) {
        For (j, i, nn) {
            if (get_mex (i, j) != a[i][j]) return;
        }
    }
    For (i, 1, nn) ans.push_back (bb[i] - 1);
    ff = 1;
}
void dfs (int x) {
    if (ff) return;
    if (x == nn + 1) {
        check ();
        return;
    }
    For (i, 1, nn) {
        if (!usee[i]) {
            usee[i] = 1;
            bb[x] = i;
            dfs (x + 1);
            usee[i] = 0;
        }
    }
}
int ccc (int l, int r) {
    if (l == r) return l;
    int mid = l + r >> 1;
    if (query (l, mid) != 0) return ccc (l, mid);
    return ccc (mid + 1, r);
}
vector <int> get() {
    fff.clear ();
    vector <int> ret, rrat;
    For (i, 0, nn - 1) usss[i] = getloc[i] = 0;
    int lst = -1;
    For (i, 0, nn - 1) {
        if (aa[i] != -1) {
            getloc[aa[i] ] = i;
            usss[aa[i] ] = 1;
            if (lst != -1) {
                fff.push_back (make_pair (min (lst, aa[i]), max (lst, aa[i] ) ) );
            }
            lst = aa[i];
        }
    }
    sort (fff.begin (), fff.end () );
    For (i, 0, nn - 1) if (!usss[i]) rrat.push_back (i);
    sort (rrat.begin (), rrat.end (), greater <int> () );
    for (pair <int, int> pp : fff) {
        int x = pp.first, y = pp.second;
        int xx = min (getloc[x], getloc[y]), yy = max (getloc[x], getloc[y]);
        ++ xx;
        -- yy;
        For (i, xx, yy) {
            aa[i] = rrat.back ();
            rrat.pop_back ();
        }
    }
    For (i, 0, nn - 1) {
        if (aa[i] == -1) {
            aa[i] = rrat.back ();
            rrat.pop_back ();
        }
    }
    For (i, 0, nn - 1) ret.push_back (aa[i]);
    return ret;
}
std::vector<int> perm(int n) {
    ff = 0;
    nn = n;
    ans.clear ();
    For (i, 0, nn - 1) aa[i] = -1;
    int xx = query (1, nn - 1), yy = query (0, nn - 2), h = 1, t = nn - 2;
    getloc[xx] = 0;
    getloc[yy] = nn - 1;
    aa[0] = xx;
    aa[nn - 1] = yy;
    while (h <= t) {
        if (xx < yy) {
            int zz = query (getloc[xx], t - 1);
            if (zz != yy) {
                aa[t] = zz;
                getloc[zz] = t;
                yy = zz;
            }
            -- t;
        } else {
            int zz = query (h + 1, getloc[yy]); 
            if (zz != xx) {
                aa[h] = zz;
                getloc[zz] = h;
                xx = zz;
            }
            ++ h;
        }
    }
    return get ();
}/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static0
*/
