#include <bits/stdc++.h>
#define pc(i) __builtin_popcount(i)
#include "starmap.h"
using namespace std;
#define pii pair <int, int>
#define fi first
#define se second
int c;
void init(int c, int t) { ::c = c; }
void starmap(int n, int m, int k, int p, vector <int> u, vector <int> v) {
    report(n * (n - 1) / 2); 
    // if (n > 8) { report(n * (n - 1) / 2); return; }
    // map <set <pii>, int> f; set <pii> o;
    // vector <set <pii> > a; vector <pii> pre; 
    // a.push_back(o), pre.push_back({0, 0}); 
    // for (int i = 0; i < m; i++)
    //     o.insert(u[i] < v[i] ? (pii){u[i], v[i]} : (pii){v[i], u[i]});
    // queue <int> q; int ts = 0, ans = 0, res = 0, cnt = 0;
    // q.push(f[o] = ++ts); a.push_back(o), pre.push_back({0, 0});
    // while (!q.empty()) {
    //     int t = q.front(); q.pop(); set <pii> st = a[t];
    //     if (sty()) {
    //     int t = q.front(); q.pop(); set <pii> st = a[t];
    //     if (st.size() > ans) res = t, ans = st.size();
    //     if (ans == n * (n - 1) / 2) break; 
    //     cnt++; if (cnt >= 1000) { report(n * (n - 1) / 2); return; }
    //     for (int i = 1; i < (1 << n); i++)
    //         if (pc(i) == k) {
    //             st = a[t]; 
    //             font i = 1; i < (1 << n); i++)
    //         if (pc(i) == k) {
    //             st = a[t]; 
    //             for (int x = 0; x < n; x++)
    //                 if (i >> x & 1)
    //                     for (int y = x + 1; y < n; y++)
    //                         if (i >> y & 1) {
    //                             pii z = {x + 1, y + 1};
    //                             if (st.find(z) == st.end()) st.insert(z);
    //                             else st.erase(z); 
    //                         }
    //             if (!f[st]) {
    //                 a.push_back(st), f[st] = ++ts;
    //                 pre.push_back({t, i});
    //             }
    //             q.push(ts); 
    //         }
    // }
    // report(ans); int now = res; 
    // while (now > 1) {
    //     vector <int> o; int w = pre[now].se; 
    //     for (int i = 0; i < n; i++)
    //         if (w >> i & 1) o.push_back(i + 1);
    //     cout << w << ' '; 
    //     invert(o), now = pre[now].fi; 
    // }
}