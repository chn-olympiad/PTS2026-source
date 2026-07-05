#include<bits/stdc++.h>
#include "perm.h"

int tid;

int N;
constexpr int maxn = 3e4 + 3;

void init(int c, int t) {
    //freopen("perm1.in", "r", stdin);
    //freopen("perm.in", "r", stdin);
    //freopen("perm.out", "w", stdout);
    tid = c;
    return;
}

int a[maxn];
int root_r[maxn], root_l[maxn];
int fid_r(int x) {return x ^ root_r[x] ? root_r[x] = fid_r(root_r[x]) : x;}
int fid_l(int x) {return x ^ root_l[x] ? root_l[x] = fid_l(root_l[x]) : x;}
int qqqqq(int l, int r) {
    if(l == 1 && r == N) return N;
    return query(l - 1, r - 1);
}
std::vector<int> perm(int n) {
    N = n;
    std::vector<int> ans;
    ans.clear();
    if(9 <= tid && tid <= 10) {
        for(int i = 1; i <= n; i ++) a[i] = -1, root_r[i] = i;
        root_r[n + 1] = n + 1;
        a[1] = 0;
        root_r[1] = 2;
        int mex = 1;
        for(int i = 2, o; i <= n; i ++) {
            o = qqqqq(1, i);
            if(o > mex) {
                for(int j = mex + 1, rt = fid_r(1); j < o; j ++, rt = fid_r(rt)) {
                    a[rt] = j;
                    root_r[rt] = rt + 1;
                }
                a[i] = mex;
                root_r[i] = i + 1;
                mex = o;
            }
        }
        for(int i = 1; i <= n; i ++) {
            ans.push_back(a[i]);
            //std::cerr << a[i] << ' ';
        }
    }
    else if(11 <= tid && tid <= 12) {
        for(int i = 1; i <= n; i ++) a[i] = -1;
        int l, r, mid, fit;
        l = 1, r = n + 1;
        int ooo;
        while(l < r) {
            mid = (l + r) >> 1;
            ooo = qqqqq(1, mid);
            if(ooo) {
                fit = mid;
                r = mid;
            }
            else l = mid + 1;
        }
        int pl = fit, pr = fit;
        a[fit] = 0;
        for(int i = 1; i < n; i ++) {
            if(pl == 1) a[++ pr] = i;
            else if(pr == n) a[-- pl] = i;
            else {
                ooo = qqqqq(pl - 1, pr);
                if(ooo > i) a[-- pl] = i;
                else a[++ pr] = i;
            }
        }
        for(int i = 1; i <= n; i ++) {
            ans.push_back(a[i]);
            //std::cerr << a[i] << ' ';
        }
    }
    else {
        for(int i = 1; i <= n; i ++) a[i] = -1, root_r[i] = i, root_l[i] = i;
        root_r[n + 1] = n + 1;
        root_l[0] = 0;
        int pl, pr;
        int l, r, mid, fit;
        l = 1, r = n + 1;
        while(l < r) {
            mid = (l + r) >> 1;
            pr = qqqqq(1, mid);
            if(pr) {
                fit = mid;
                r = mid;
            }
            else l = mid + 1;
        }
        pl = pr = fit;
        a[fit] = 0;
        root_l[fit] = fit - 1;
        root_r[fit] = fit + 1;
        for(int i = 1, o; i <= n; i ++) {
            o = qqqqq(i, i);
            if(o == 1) {
                a[i] = 0;
                root_r[i] = i + 1;
                root_l[i] = i - 1;
                pl = i;
                pr = i;
                break;
            }
        }
        int nowfind = 1, mex, qry;
        while(nowfind < n) {
            if(pr == n || ((qry = qqqqq(1, pr)) > nowfind)) {
                l = 1, r = pl;
                while(l < r) {
                    mid = (l + r) >> 1;
                    qry = qqqqq(mid, pr);
                    if(qry > nowfind) {
                        mex = qry;
                        fit = mid;
                        l = mid + 1;
                    }
                    else r = mid;
                }
                for(int i = nowfind, rt = fit; i < mex; i ++, rt = fid_r(rt)) {
                    a[rt] = i;
                    root_r[rt] = rt + 1;
                    root_l[rt] = rt - 1;
                }
                pl = fit;
                nowfind = mex;
            }
            else {
                l = pr + 1, r = n + 1;
                while(l < r) {
                    mid = (l + r) >> 1;
                    qry = qqqqq(pl, mid);
                    if(qry > nowfind) {
                        mex = qry;
                        fit = mid;
                        r = mid;
                    }
                    else l = mid + 1;
                }
                for(int i = nowfind, rt = fit; i < mex; i ++, rt = fid_l(rt)) {
                    a[rt] = i;
                    root_r[rt] = rt + 1;
                    root_l[rt] = rt - 1;
                }
                pr = fit;
                nowfind = mex;
            }
        }
        for(int i = 1; i <= n; i ++) {
            ans.push_back(a[i]);
            //std::cerr << a[i] << ' ';
        }
    }
    return ans;
}
// g++ grader.cpp main.cpp -o perm -std=gnu++14 -O2 -static
