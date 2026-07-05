#include <bits/stdc++.h>
#include <cassert>
#include "perm.h"
#ifdef LOCAL
#define debug(...) fprintf(stderr, __VA_ARGS__)
#else
#define debug(...) ((void)0)
#endif

#define FOR(i, a, b) for (ui i = a; i <= (b); ++i)
#define REP(i, a, b) for (ui i = a; i < (b); ++i)
#define RFOR(i, a, b) for (ui i = (a) + 1; i-- > (b); )
#define RREP(i, a, b) for (ui i = a; i > (b); --i)

using namespace std;
using namespace literals;
using uc = unsigned char;
using ui = unsigned int;
using i64 = long long;
using u64 = unsigned long long;

ui tid, tc;

void init(int c, int t) {
    tid = c;
    tc = t;
}
int ca;
vector<int> perm(int n) {
    ++ca;
    // debug("case %d\n", ca);
    vector<int> ans(n, n), lim(n, 0);
    int las = n, p0 = -1;
    for (int i = 1; i < n; ++i) {
        int res = query(i, n - 1);
        if (res < las) {
            ans[i - 1] = res;
            las = res;
            if (res == 0) {
                p0 = i - 1;
                break;
            }
        } else {
            lim[i - 1] = res + 1;
        }
    }
    // debug("p0=%d\n", p0);
    las = n;
    for (int i = n - 2; i >= p0; --i) {
        int res = query(0, i);
        if (res < las) {
            ans[i + 1] = res;
            las = res;
        } else {
            lim[i + 1] = res + 1;
        }
    }
    // debug("lim: ");
    // for (int i : ans) {
        // debug("%u ", i);
    // }
    // debug("\n");
    // debug("ans: ");
    // for (int i : ans) {
        // debug("%u ", i);
    // }
    // debug("\n");
    vector<uc> vis(n, false);
    vector<pair<int, int>> todo;
    for (int i = 0; i < n; ++i) {
        if (ans[i] != n) {
            vis[ans[i]] = true;
        } else {
            todo.emplace_back(lim[i], i);
        }
    }
    vector<int> alt;
    for (int i = 0; i < n; ++i) {
        if (!vis[i]) {
            alt.push_back(i);
        }
    }
    // debug("lim[2]=%u\n", lim[2]);
    sort(todo.begin(), todo.end(), greater<>{});
    for (ui i = 0; i < todo.size(); ++i) {
        assert(alt.back() >= lim[todo[i].second]);
        ans[todo[i].second] = alt.back();
        alt.pop_back();
    }
    // debug("last: ");
    // for (int i : ans) {
        // debug("%u ", i);
    // }
    // debug("\n");
    return ans;
}
