#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int query(int l, int r);

constexpr int MAXN = 3e4 + 5;

int zeropos;
int pre[MAXN], suf[MAXN];
vector<int> ans;
bool vis[MAXN];

void init(int c, int t) {
}

int ask(int l, int r) {
    return query(l - 1, r - 1);
}

vector<int> perm(int n) {
    memset(pre, 0, sizeof pre);
    memset(suf, 0, sizeof suf);
    memset(vis, 0, sizeof vis);
    zeropos = -1;
    ans.clear();

    suf[1] = pre[n] = n;
    for (int i = n - 1; i >= 1; i--) {
        pre[i] = ask(1, i);
        if (pre[i] == 0) {
            zeropos = i + 1;
            break;
        }
    }
    for (int i = 2; i <= zeropos; i++) {
        suf[i] = ask(i, n);
    }
    // for (int i = 1; i <= n; i++) {
    //     cerr << pre[i] << " ";
    // }
    // cerr << endl;
    // for (int i = 1; i <= n; i++) {
    //     cerr << suf[i] << " ";
    // }
    // cerr << endl;
    ans = vector<int>(n);
    ans[zeropos - 1] = 0;
    // vector<int> c;
    // for (int i = zeropos; i <= n; i++) {
    //     c.emplace_back(pre[i]);
    // }
    // for (int i = 1; i <= zeropos; i++) {
    //     c.emplace_back(suf[i]);
    // }
    // sort(c.begin(), c.end());
    // c.erase(unique(c.begin(), c.end()), c.end());
    int p = zeropos, q = zeropos;
    int lastt = 0;
    set<int> unvis;
    vis[zeropos] = true;
    // cerr << zeropos << " ";
    // cerr << endl;
    while (p != n || q != 1) {
        // cerr << p << " " << q << endl;
        int t = min(pre[p], suf[q]);
        // if (t == 26) {
        //     cerr << "!!!" << p << " " << q << endl;
        // }
        // if (t == 29) {
        //     cerr << "!!!" << p << " " << q << endl;
        // }
        for (int i = lastt + 1; i < t; i++) {
            int u = *unvis.begin();
            unvis.erase(unvis.begin());
            vis[u] = true;
            ans[u - 1] = i;
        }
        if (pre[p] < suf[q]) {
            while (pre[p] == t && p < n) p++, unvis.insert(p);
            ans[p - 1] = t;
            vis[p] = true;
            unvis.erase(p);
        } else {
            while (suf[q] == t && q > 1) q--, unvis.insert(q);
            ans[q - 1] = t;
            vis[q] = true;
            unvis.erase(q);
        }

        lastt = t;
    }
    for (int i = lastt + 1; i < n; i++) {
        int u = *unvis.begin();
        unvis.erase(unvis.begin());
        vis[u] = true;
        ans[u - 1] = i;
    }
    // for (int x : ans) cerr << x << " ";
    // cerr << endl;
    return ans;
}