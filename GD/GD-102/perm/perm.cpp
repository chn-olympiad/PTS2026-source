#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;

template<typename T> void chk_min(T &x, const T &y) { x = x < y ? x : y; }
template<typename T> void chk_max(T &x, const T &y) { x = x < y ? y : x; }
template<typename T> T lowbit(T x) { return x & -x; }

void init(int c, int t) {}

vector<int> perm(int n) {
    vector<int> pre(n, 0), suf(n, 0), lim(n, 0);
    int pos0 = n - 1;
    for (int i = 0; i < n - 1; ++i) {
        pre[i] = query(i + 1, n - 1);
        if (!pre[i]) { pos0 = i; break; }
    }
    for (int i = n - 1; i > pos0; --i) suf[i] = query(0, i - 1);
    vector<int> p(n, -1);
    p[0] = pre[0], p[n - 1] = suf[n - 1];
    for (int i = 1; i < n; ++i)
        if (pre[i] != pre[i - 1]) p[i] = pre[i];
        else chk_max(lim[i], pre[i] + 1);
    for (int i = n - 2; ~i; --i)
        if (suf[i] != suf[i + 1]) p[i] = suf[i];
        else chk_max(lim[i], suf[i] + 1);
    vector<bool> vis(n);
    vector<pii> pos;
    vector<int> num;
    for (int i = 0; i < n; ++i) {
        int x = p[i];
        if (~x) vis[x] = 1;
        else pos.emplace_back(lim[i], i);
    }
    for (int i = n - 1; ~i; --i) if (!vis[i]) num.emplace_back(i);
    sort(pos.begin(), pos.end(), greater<>());
    int sz = pos.size();
    for (int i = 0; i < sz; ++i) p[pos[i].second] = num[i];
    return p;
}