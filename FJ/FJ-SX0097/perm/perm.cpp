#include <bits/stdc++.h>
#include "perm.h"
#define lc p << 1
#define rc p << 1 | 1

using namespace std;

typedef pair<int, int > pii;

int vis[30001], f[2][30001], s[30001], nxt[30003], pre[30001], C = 0;
vector<int > ans;

int T[120005], t[120005];

void build(int p, int l, int r) {
    if (l == r)
        return void(T[p] = nxt[l]);
    int mid = (l + r) >> 1;
    build(lc, l, mid); build(rc, mid + 1, r);
}

void mdf(int p, int l, int r, int L, int R, int k) {
    if (l >= L && r <= R)
        return void(T[p] = t[p] = k);
    int mid = (l + r) >> 1;
    if (mid >= L)
        mdf(lc, l, mid, L, R, k);
    if (mid < R)
        mdf(rc, mid + 1, r, L, R, k);
}

int qry(int p, int l, int r, int P) {
    if (l == r && l == P)
        return T[p];
    int mid = (l + r) >> 1;
    if (t[p])
        T[lc] = T[rc] = t[lc] = t[rc] = t[p], t[p] = 0;
    if (mid >= P)
        return qry(lc, l, mid, P);
    else    
        return qry(rc, mid + 1, r, P);
}

void init(int c, int t) {
    C = c;
    return ;
}

vector<int > perm(int n) {
    ans.clear(); ans.resize(n); 
    memset(vis, 0, sizeof(vis));
    memset(s, 0, sizeof(s));
    memset(nxt, 0, sizeof(nxt));
    memset(pre, 0, sizeof(pre));
    memset(t, 0, sizeof(t));
    memset(T, 0, sizeof(T));
    for (int i = 0; i < n; i++)
        f[0][i] = n, f[1][i] = -1;
    int l = 0, r = n - 1, u, mx1, mx2;
    while (l < r) {
        int mid = (l + r) >> 1;
        u = query(l, mid);
        if (!u)
            l = mid + 1;
        else
            r = mid;
    } ans[r] = 0; vis[0] = 1;
    mx1 = query(r, n - 1); mx2 = query(0, r);
    if (mx1 != 1) {
        u = 1;
        for (int i = r + 1; i < n; i++) {
            int v = query(0, i); 
            if (v > u) {
                ans[i] = u, vis[u] = 1;
                for (int j = u + 1; j < v; j++)
                    f[0][j] = i; u = v;
            }
        } u = mx1;
        for (int i = r - 1; ~i; i--) {
            int v = query(i, n - 1); 
            if (v > u) {
                ans[i] = u, vis[u] = 1;
                for (int j = u + 1; j < v; j++)
                    f[1][j] = i; u = v;
            }
        } 
    } else {
        u = 1;
        for (int i = r - 1; ~i; i--) {
            int v = query(i, n - 1); 
            if (v > u) {
                ans[i] = u, vis[u] = 1;
                for (int j = u + 1; j < v; j++)
                    f[1][j] = i; u = v;
            }
        } u = mx2;
        for (int i = r + 1; i < n; i++) {
            int v = query(0, i); 
            if (v > u) {
                ans[i] = u, vis[u] = 1;
                for (int j = u + 1; j < v; j++)
                    f[0][j] = i; u = v;
            }
        } 
    } if (C != 9 && C != 10) {
        if (mx1 != 1)
            for (int i = 1; i < mx1; i++) {
                if (!vis[i])
                    f[1][i] = max(f[1][i], r);
            }
        else
            for (int i = 1; i < mx2; i++) {
                if (!vis[i])
                    f[0][i] = min(f[0][i], r); 
            }
    } if (!r && !ans[0])
        s[0] = 1; 
    for (int i = 1; i < n; i++)
        s[i] = s[i - 1] + int(r != i && !ans[i]);
    priority_queue<pii, vector<pii >, greater<pii > > H;
    for (int i = 1; i < n; i++)
        if (!vis[i])
            H.push({s[f[0][i]] - (~f[1][i] ? s[f[1][i]] : 0), i});
    u = 0; 
    while (ans[u] || r == u) u++;
    for (int i = 1; i <= u + 1; i++)
        nxt[i] = u; pre[u] = -1;
    for (int v = u + 1; v < n; v++)
        if (!ans[v] && r != v) {
            for (int i = u; i < v; i++)
                nxt[i + 2] = v; pre[v] = u, u = v;
        } build(1, 1, n + 1); 
    while (!H.empty()) {
        pii p = H.top(); H.pop();
        int u = p.second;
        int pos = qry(1, 1, n + 1, f[1][u] + 2); ans[pos] = u;
        mdf(1, 1, n + 1, pre[pos] + 2, pos + 1, nxt[pos + 2]), pre[nxt[pos + 2]] = pre[pos], nxt[pre[pos] + 2] = nxt[pos + 2];
    } return ans;
}
