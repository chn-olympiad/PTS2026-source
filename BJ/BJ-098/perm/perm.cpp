#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N = 3e4 + 5;
int Case, a[N], n, vis[N], pre[N], bl[N], br[N];

void init (int c, int t) {
    Case = c;
    return ;
}

vector<int> solve1 () {
    for (int i = 1; i <= n; ++i) a[i] = -1, vis[i - 1] = 0;
    for (int i = 0; i <= n; ++i) bl[i] = br[i] = -1;
    int pl = 1, pr = n, l = n, r = n;
    while (pl <= pr) {
        int mid = pl + pr >> 1;
        if (query(0, mid - 1) > 0) l = r = mid, pr = mid - 1;
        else pl = mid + 1;
    }
    a[l] = 0, vis[0] = 1;
    int tmp = 1;
    for (int v = 1; v < n; ++v) {
        if (tmp > v) {bl[v] = l, br[v] = r; continue ;}
        int pv = -1, pl = r + 1, pr = n;
        while (pl <= pr) {
            int mid = pl + pr >> 1;
            if (query(l - 1, mid - 1) > v) pv = mid, pr = mid - 1;
            else pl = mid + 1;
        }
        if (pv != -1) a[pv] = v, vis[v] = 1, r = pv;
        if (pv == -1) {
            pl = 1, pr = l - 1;
            while (pl <= pr) {
                int mid = pl + pr >> 1;
                if (query(mid - 1, r - 1) > v) pv = mid, pl = mid + 1;
                else pr = mid - 1;
            }
            if (pv != -1) a[pv] = v, vis[v] = 1, l = pv;
        }
        tmp = query(l - 1, r - 1);
    }
    for (int v = 0; v < n; ++v) {
        if (bl[v] == -1) continue ;
        for (int i = bl[v]; i <= br[v]; ++i)
            if (a[i] == -1) {
                a[i] = v, vis[v] = 1;
                break ;
            }
    }
    vector <int> q;
    for (int i = 1; i <= n; ++i) q.push_back(a[i]);
    return q;
}

vector <int> solve2 () {
    for (int i = 0; i <= n; ++i) vis[i] = 0, a[i] = -1;
    pre[1] = 1;
    for (int i = 2; i <= n; ++i) pre[i] = query(0, i - 1);
    a[1] = 0, vis[0] = 1;
    int v = 1;
    for (int i = 2; i <= n; ++i) {
        if (pre[i] > v) {
            a[i] = v, vis[v] = 1;
            v = pre[i];
        }
    }
    int now = 0;
    for (int i = 1; i <= n; ++i) {
        if (a[i] != -1) continue ;
        while (now < n && vis[now]) now++;
        if (now != n) a[i] = now, vis[now] = 1;
    }
    vector <int> q;
    for (int i = 1; i <= n; ++i) q.push_back(a[i]);
    return q;
}

vector <int> solve3 () {
    for (int i = 0; i <= n; ++i) vis[i] = 0, a[i] = -1;
    int pl = 1, pr = n, l = n, r = n;
    while (pl <= pr) {
        int mid = pl + pr >> 1;
        if (query(0, mid - 1) > 0) l = r = mid, pr = mid - 1;
        else pl = mid + 1;
    }
    a[l] = 0;
    int v = 1;
    while (l >= 1 && r <= n) {
        int tmpl = (l == 1) ? 0 : query(l - 2, r - 1);
        int tmpr = (r == n) ? 0 : query(l - 1, r);
        if (tmpl > v) a[--l] = v, vis[v] = 1;
        else a[++r] = v, vis[v] = 1;
        ++v;
    }
    int now = 0;
    for (int i = 1; i <= n; ++i) {
        if (a[i] != -1) continue ;
        while (now < n && vis[now]) now++;
        if (now != n) a[i] = now, vis[now] = 1;
    }
    vector <int> q;
    for (int i = 1; i <= n; ++i) q.push_back(a[i]);
    return q;
}

vector<int> perm (int tn) {
    n = tn;
    if (Case <= 8) return solve1();
    else if (Case <= 10) return solve2();
    else if (Case <= 12) return solve3();
    else return solve1();
}
// g++ grader.cpp brute_perm.cpp -o brute_perm -std=gnu++14 -O2 -static
