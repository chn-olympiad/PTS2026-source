// Bruteforce + A - 25pts.

#include "perm.h"
#include <bits/stdc++.h>
#define pr(x) (x - 1)
using namespace std;

constexpr int N = 10;

int c, t;

void init(int c, int t) { return ::c = c, ::t = t, void(); }

vector <int> perm(int n) {
    if (n > 50) { // A.
        vector <int> mex(n), ans(n), fl(n, 0);
        for (int r = 0; r < n; ++r) mex[r] = query(0, r);

        ans[0] = 0, fl[0] = 1;
        for (int r = 1; r < n; ++r) if (mex[pr(r)] < mex[r]) ans[r] = mex[pr(r)], fl[ans[r]] = 1;

        queue <int> q;
        for (int x = 0; x < n; ++x) if (!fl[x]) q.push(x);

        for (int r = 1; r < n; ++r) if (!ans[r]) ans[r] = q.front(), q.pop();

        return ans;
    }
    
    // BruteForce.

    vector <int> ans;
    for (int i = 0; i < n; ++i) ans.emplace_back(i);

    int mex[N][N];
    for (int l = 0; l < n; ++l) for (int r = l; r < n; ++r) mex[l][r] = query(l, r);

    auto chk = [&](const vector <int> &res) -> bool {
        bool Fl = true;

        for (int l = 0; l < n; ++l) {
            vector <int> fl(N, 0);
            bool flag = true;
            for (int r = l; r < n; ++r) {
                fl[res[r]] = 1;
                int now = 0;
                while (now < n && fl[now]) ++now;
                
                if (now != mex[l][r]) { flag = false; continue; }
            }
            if (!flag) { Fl = false; break; }
        }

        return Fl;
    };

    do if (chk(ans)) break;
    while (next_permutation(ans.begin(), ans.end()));

    return ans;
}