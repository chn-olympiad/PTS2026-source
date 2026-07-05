#include "perm.h"
#include <bits/stdc++.h>
int C;
void init(int c, int t) { C = c; return; }
std::vector<int> perm(int n) {
    std::map<std::pair<int, int>, int> mp;
    auto qry = [&](int l, int r) -> int {
        if (mp.count(std::make_pair(l, r))) return mp[std::make_pair(l, r)];
        return mp[std::make_pair(l, r)] = query(l, r);
    };
    std::set<int> ep;
    for (int i = 0; i < n; i++) ep.insert(i);
    std::vector<int> res(n, -1);
    int l = 0, r = n - 1, mid, temp = -1;
    while (l < r) {
        mid = (l + r) >> 1;
        int t = qry(0, mid);
        if (t >= 1) r = mid, temp = t;
        else l = mid + 1;
    }
    res[l] = 0;
    ep.erase(l);
    if ((C == 13 || C == 14 || C <= 3)) {
        int ll = l, rr = l, mex = 1;
        while (ll > 0 || rr < n - 1) {
            if (ll > 0 && (rr == n - 1 || qry(0, rr) > mex)) {
                int i = ll - 1, tmp = -1;
                {
                    int l = 0, r = ll - 1, mid;
                    while (l < r) {
                        mid = (l + r + 1) >> 1;
                        int t = qry(mid, rr);
                        if (t > mex) l = mid, tmp = t;
                        else r = mid - 1;
                    }
                    i = l;
                }
                res[i] = mex;
                ep.erase(i);
                ll = i;
                int Vl = mex + 1;
                if (tmp == -1) tmp = qry(ll, rr);
                mex = tmp;
                for (int i = Vl; i < mex; i++) {
                    auto it = ep.lower_bound(ll);
                    res[*it] = i;
                    ep.erase(it);
                }
            } else {
                int i = rr + 1, tmp = -1;
                {
                    int l = rr + 1, r = n - 1, mid;
                    while (l < r) {
                        mid = (l + r) >> 1;
                        int t = qry(ll, mid);
                        if (t > mex) r = mid, tmp = t;
                        else l = mid + 1;
                    }
                    i = l;
                }
                res[i] = mex;
                ep.erase(i);
                rr = i;
                int Vl = mex + 1;
                if (tmp == -1) tmp = qry(ll, rr);
                mex = tmp;
                for (int i = Vl; i < mex; i++) {
                    auto it = ep.lower_bound(ll);
                    res[*it] = i;
                    ep.erase(it);
                }
            }
        }
    } else {
        int mex = temp;
        std::vector<bool> mk(n);
        mk[0] = true;
        std::vector<std::pair<int, int>> V(n, std::make_pair(0, n - 1));
        const int z = l;
        if (mex == -1) mex = qry(0, z);
        int lmex = 0;
        for (int j = lmex; j < mex; j++) V[j].second = z - 1;
        lmex = mex;
        for (int i = z + 1; i < n; i++) {
            if ((mex = qry(0, i)) > lmex) {
                for (int j = lmex; j < mex; j++) V[j].second = i - 1;
                mk[res[i] = lmex] = true;
                ep.erase(i);
                lmex = mex;
            }
        }
        mex = qry(z, n - 1);
        lmex = 0;
        for (int j = lmex; j < mex; j++) V[j].first = z + 1;
        lmex = mex;
        for (int i = z - 1; i >= 0; i--) {
            if ((mex = qry(i, n - 1)) > lmex) {
                for (int j = lmex; j < mex; j++) V[j].first = i + 1;
                mk[res[i] = lmex] = true;
                ep.erase(i);
                lmex = mex;
            }
        }
        for (int i = 0; i < n; i++) {
            if (mk[i]) continue;
            auto it = ep.lower_bound(V[i].first);
            res[*it] = i;
            ep.erase(it);
        }
    }
    return res;
}