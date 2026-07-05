#include "perm.h"
#include <bits/stdc++.h>
#define PII pair<int, int>
using namespace std;
const int N = 1e5 + 5;

int cid;
void init(int c, int t) { cid = c; return; }

set<int> s;
int ans[N];
inline void push_f(int x) { auto it = s.begin(); ans[(*it)] = x, s.erase(it); }
inline void push_b(int x) { auto it = s.end(); --it; ans[(*it)] = x, s.erase(it); }

map< PII, int > mp;
inline int ask(int l, int r) {
    if (mp[{l, r}]) return mp[{l, r}];
    return mp[{l, r}] = query(l, r);
}

inline int findzero(int n) {
    int l = 0, r = n - 1;
    while (l < r) {
        int mid = l + r >> 1;
        if (ask(l, mid) > 0) r = mid;
        else l = mid + 1;
    } return l;
}

std::vector<int> perm(int n) {
    bool flagB = 0;
    if (cid == 11 || cid == 12) flagB = 1;
    s.clear(), mp.clear();
    int pos0;
    if (cid == 9 || cid == 10) pos0 = 0;
    else pos0 = findzero(n);
    // for (int i = 0; i <= n - 1; i++)
    //     if (query(i, i) == 1) { pos0 = i; break; }
    for (int i = 0; i <= n - 1; i++) ans[i] = -1;
    ans[pos0] = 0;
    int l = pos0, r = pos0, lim = 1;
    while (l > 0 || r < n - 1) {
        int nxt = 0, L = 0, R = 0;
    
        if (l > 0 && ask(0, r) > lim) {  // go left
            // nxt = l;
            // while (nxt > 0 && ask(nxt - 1, r) == lim) --nxt;
            // --nxt;
            
            L = 0, R = l - 1;
            while (L < R) {
                int mid = L + R + 1 >> 1;
                int t = ask(mid, r);
                if (flagB && t - lim == l - mid) { L = mid; break; }
                if (t == lim) R = mid - 1;
                else L = mid;
            } nxt = L;
            
            for (int i = nxt; i < l; i++) s.insert(i);
            int newlim = ask(nxt, r);
            if (flagB) {
                for (int i = newlim - 1; i >= lim; i--) push_f(i);
            } else {
                for (int i = lim; i < newlim; i++) push_f(i);
            }
            lim = newlim, l = nxt;
        } else if (r < n - 1 && ask(l, n - 1) > lim) {   // go right
            // nxt = r;
            // while (nxt < n - 1 && ask(l, nxt + 1) == lim) ++nxt;
            // ++nxt;

            L = r + 1, R = n - 1;
            while (L < R) {
                int mid = L + R >> 1;
                int t = ask(l, mid);
                if (flagB && t - lim == mid - r) { L = mid; break; }
                if (ask(l, mid) == lim) L = mid + 1;
                else R = mid;
            } nxt = L;

            for (int i = r + 1; i <= nxt; i++) s.insert(i);
            int newlim = ask(l, nxt);
            if (flagB) {
                for (int i = newlim - 1; i >= lim; i--) push_b(i);
            } else {
                for (int i = lim; i < newlim; i++) push_b(i);
            }
            lim = newlim, r = nxt;
        } else {
            for (int i = 1; i < l; i++) s.insert(i);
            for (int i = r + 1; i < n; i++) s.insert(i);
            break;
        }
    }
    bool t = 0;
    while (lim < n) {
        if (t) push_b(lim);
        else push_f(lim);
        t ^= 1, ++lim;
    }
    // for (int i = 0; i < n; i++) cout << ans[i] << ' '; puts("");
    vector<int> Ans; Ans.clear();
    for (int i = 0; i < n; i++) Ans.push_back(ans[i]);
    return Ans;
}