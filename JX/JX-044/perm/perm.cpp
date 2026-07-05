#include "perm.h"
#include <queue>
#include <cstdio>
using namespace std;

void init(int c, int t) {
    return;
}

int queryl(vector<int> & nowans, int l, int r, int x) {
    if (nowans[l] != -1) {
        if (nowans[l] < x) {
            return nowans[l];
        } else {
            return x;
        }
    } else {
        return query(l + 1, r);
    }
}

int queryr(vector<int> & nowans, int l, int r, int x) {
    if (nowans[r] != -1) {
        if (nowans[r] < x) {
            return nowans[r];
        } else {
            return x;
        }
    } else {
        return query(l, r - 1);
    }
}

std::vector<int> perm(int n) {
    vector<int> ans, vis;
    queue<int> gx;
    for (int i = 0; i < n; i++) {
        ans.push_back(-1);
        vis.push_back(0);
    }
    int nowl = 0, nowr = n - 1, now = n;
    while (nowl < nowr) {
        int ql = queryl(ans, nowl, nowr, now);
        if (ql == now) {
            while (vis[gx.front()]) {
                gx.pop();
            }
            ans[nowl] = gx.front();
            gx.pop();
            ++nowl;
            continue;
        }
        ans[nowl] = ql;
        vis[ql] = true;
        int qr = queryr(ans, nowl, nowr, now);
        if (qr == now) {
            while (vis[gx.front()]) {
                gx.pop();
            }
            ans[nowr] = gx.front();
            gx.pop();
            --nowr;
            continue;
        }
        ans[nowr] = qr;
        vis[qr] = true;
        if (ql > qr) {
            ++nowl;
            for (int i = ql + 1; i <= now && i < n; i++) {
                if (!vis[i]) {
                    gx.push(i);
                }
            }
            now = ql;
        } else {
            --nowr;
            for (int i = qr + 1; i <= now && i < n; i++) {
                if (!vis[i]) {
                    gx.push(i);
                }
            }
            now = qr;
        }
    }
    ans[nowl] = 0;
    return ans;
}