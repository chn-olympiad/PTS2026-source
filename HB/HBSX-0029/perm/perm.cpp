#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define rep(i, l, r, ...) for (int i = int(l), ##__VA_ARGS__; i <= int(r); ++i)
#define per(i, r, l, ...) for (int i = int(r), ##__VA_ARGS__; i >= int(l); --i)
#define ep emplace
#define eb emplace_back
#define SZ(x) int((x).size())
#define fi first
#define se second
#define mid (((r) + (l)) >> 1)
typedef vector<int> vi;
int C, T;
void init(int c, int t) { C = c, T = t; }
namespace SUB123 {
    int ask(vi &p, int l, int r) {
        int n = SZ(p);
        vi s(n);
        rep(i, l, r) s[p[i]] = 1;
        rep(i, 0, n - 1) if (!s[i]) return i;
        return n;
    }
    vi perm(int n) {
        vector<vi> a(n, vi(n));
        rep(i, 0, n - 1) rep(j, i, n - 1) a[i][j] = query(i, j);
        vi p(n);
        iota(p.begin(), p.end(), 0);
        int p0 = 0;
        rep(i, 0, n - 1) if (a[i][i]) p0 = i;
        do {
            if (p[p0])
                continue;
            auto chk = [&]() -> bool {
                rep(i, 0, p0) rep(j, p0, n - 1) if (ask(p, i, j) != a[i][j]) return 0;
                return 1;
            };
            if (chk())
                return p;
        } while (next_permutation(p.begin(), p.end()));
        return {1, 1, 4, 5, 1, 4};
    }
}
namespace SUBB {
    vi perm(int n) {
        vi res(n);
        auto ask0_logn = [&](auto &&ask0_logn, int l, int r) -> int {
            if (l == r)
                return l;
            return query(l, mid) ? ask0_logn(ask0_logn, l, mid) : ask0_logn(ask0_logn, mid + 1, r);
        };
        int p0 = ask0_logn(ask0_logn, 0, n - 1);
        res[p0] = 0;
        int L = p0, R = p0, now = 0;
        while (L > 0 && R < n - 1) {
            int ql = query(L - 1, R);
            if (ql == now + 1)
                res[++R] = ++now;
            else
                res[--L] = ++now;
        }
        while (L > 0)
            res[--L] = ++now;
        while (R < n - 1)
            res[++R] = ++now;
        return res;
    }
}
namespace SUBA {
    vi perm(int n) {
        vi res(n, -1), qr(n);
        queue<int> rst;
        vector<bool> vis(n);
        res[0] = 0, qr[0] = 1;
        rep(i, 1, n - 2) if ((qr[i] = query(0, i)) != qr[i - 1]) res[i] = qr[i - 1];
        qr[n - 1] = n, res[n - 1] = qr[n - 2];
        rep(i, 0, n - 1) if (~res[i]) vis[res[i]] = 1;
        rep(i, 0, n - 1) if (!vis[i]) rst.ep(i);
        rep(i, 0, n - 1) if (!~res[i]) res[i] = rst.front(), rst.pop();
        return res;
    }
}
namespace SUB90 {
    vi perm(int n) {
        vi res(n, -1), qres(n);
        auto ask0_logn = [&](auto &&ask0_logn, int l, int r) -> int {
            if (l == r)
                return l;
            return query(l, mid) ? ask0_logn(ask0_logn, l, mid) : ask0_logn(ask0_logn, mid + 1, r);
        };
        int p0 = ask0_logn(ask0_logn, 0, n - 1);
        res[p0] = 0;
        // First, solve the important points of the left part
        if (p0 != 0) {
            per(i, p0, 1) qres[i] = query(i, n - 1);
            qres[0] = n;
            per(i, p0 - 1, 0) if (qres[i] != qres[i + 1]) res[i] = qres[i + 1];
        }
        // Then, similiarly, we solve the the important points of right part
        if (p0 != n - 1) {
            rep(i, p0, n - 2) qres[i] = query(0, i);
            qres[n - 1] = n;
            rep(i, p0 + 1, n - 1) if (qres[i] != qres[i - 1]) res[i] = qres[i - 1];
        }
        vector<bool> vis(n + 10);
        queue<int> rstv, lst, rst;
        rep(i, 0, n - 1) if (~res[i]) vis[res[i]] = 1;
        rep(i, 0, n - 1) if (!vis[i]) rstv.ep(i);
        per(i, p0 - 1, 0) if (~res[i]) lst.ep(res[i]);
        rep(i, p0 + 1, n - 1) if (~res[i]) rst.ep(res[i]);
        lst.ep(n), rst.ep(n);
        int L = p0, R = p0;
        while (L != 0 || R != n - 1) {
            // cerr << L << " " << R << endl;
            while (L > 0 && lst.front() == res[L - 1])
                L--, lst.pop();
            while (R < n - 1 && rst.front() == res[R + 1])
                R++, rst.pop();
            if (lst.front() < rst.front())
                res[--L] = rstv.front(), rstv.pop();
            if (lst.front() > rst.front())
                res[++R] = rstv.front(), rstv.pop();
        }
        // for (int x : res)
        //     cerr << x << " ";
        // cerr << endl;
        return res;
    }
}
vi perm(int n) {
    if (C >= 1 && C <= 3)
        return SUB123::perm(n);
    if (C == 9 || C == 10)
        return SUBA::perm(n);
    if (C == 11 || C == 12)
        return SUBB::perm(n);
    return SUB90::perm(n);
    // return res;
}
