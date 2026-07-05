# include <bits/stdc++.h>
# include "perm.h"
int query(int l, int r);
std::vector<int> perm(int n);
void init(int c, int t);
using namespace std;
const int MAXN = 3e4 + 10;
void init(int c, int t) {

}
int a[MAXN], pre[MAXN], suf[MAXN], flag[MAXN], mnl[MAXN], mnr[MAXN];
std::vector<int> perm(int n) {
    memset(a, 0, sizeof a);
    memset(pre, 0, sizeof pre);
    memset(suf, 0, sizeof suf);
    memset(flag, 0, sizeof flag);
    memset(mnl, 0, sizeof mnl);
    memset(mnr, 0, sizeof mnr);
    int pos = n - 1;
    suf[n] = 0;
    for (int i = 0; i < n; i++) {
        if (i == 0) suf[i] = n;
        else suf[i] = query(i, n - 1);
        if (suf[i] == 0) {
            pos = i - 1;
            break;
        }
    }
    for (int i = n - 1; i >= pos; i--) {
        if (i == n - 1) pre[i] = n;
        else pre[i] = query(0, i);
    }
    for (int i = 0; i < n; i++) a[i] = -1, flag[i] = 0;
    a[pos] = 0;
    for (int i = 0; i < pos; i++)  {
        if (suf[i + 1] != suf[i]) a[i] = suf[i + 1];
    }
    for (int i = n - 1; i > pos; i--) {
        if (pre[i] != pre[i - 1]) {
            a[i] = pre[i - 1];
        }
    }
    queue <int> q;
    int l = pos, r = pos;
    for (int i = 0; i < n; i++) if (a[i] != -1) flag[a[i]] = 1;
    mnl[0] = a[0];
    mnr[n - 1] = a[n - 1];
    for (int i = 1; i < n; i++) {
        if (a[i] == -1) mnl[i] = mnl[i - 1];
        else mnl[i] = min(mnl[i - 1], a[i]);
    }
    for (int i = n - 2; i >= 0; i--) {
        if (a[i] == -1) mnr[i] = mnr[i + 1];
        else mnr[i] = min(mnr[i + 1], a[i]);
    }
    for (int i = 0; i < n; i++) {
        if (flag[i]) continue;
        while (l > 0 && mnl[l - 1] <= i) {
            l--;
            if (a[l] == -1) q.push(l);
        }
        while (r < n - 1 && mnr[r + 1] <= i) {
            r++;
            if (a[r] == -1) q.push(r);
        }
        a[q.front()] = i;
        q.pop();
    }
    vector <int> res;
    for (int i =0; i < n; i++) res.push_back(a[i]);
    return res;
}
