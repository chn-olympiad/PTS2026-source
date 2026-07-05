#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define fs first
#define sc second

using namespace std;
using pii = pair<int, int>;

const int maxn = 1e6 + 10;

void init(int c, int t) {

}

int suf[maxn], pre[maxn];

vector<int> perm(int n) {
    rep(i, 0, n + 1) suf[i] = pre[i] = 0;
    int p = 1;
    per(i, n - 1, 1) {
        suf[i + 1] = query(0, i - 1);
        if (!suf[i + 1]) {
            p = i + 1;
            break;
        }
    }
    rep(i, 1, p - 1) pre[i] = query(i, n - 1);
    vector<int> a (n + 1), b, vis (n + 1, 0);
    a[p] = 0;
    vector<pii> qwq;
    rep(i, 1, p - 1) {
        if (pre[i] != pre[i - 1]) a[i] = pre[i], vis[a[i]] = 1;
        else qwq.push_back({pre[i], i});
    }
    per(i, n, p + 1) {
        if (suf[i] != suf[i + 1]) a[i] = suf[i], vis[a[i]] = 1;
        else qwq.push_back({suf[i], i});
    }
    rep(i, 1, n - 1) if (!vis[i]) b.push_back(i);
    sort(qwq.begin(), qwq.end(), greater<pii>());
    for (pii i : qwq) a[i.sc] = b.back(), b.pop_back();
    a.erase(a.begin());
    return a;
}
