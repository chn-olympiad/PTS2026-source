#include "perm.h"

void init(int c, int t) {return;}

std::vector<int> ans, ret, tem;
const int maxn = 6e4+5;
bool have[maxn];

std::vector<int> perm(int n) {
    ans.clear(); ret.clear(); tem.clear();
    ans.resize(n); ret.resize(n);
    for (int i = 0; i < n; ++i) ret[i] = -1, have[i] = false;
    ans[n-1] = query(0, n-2); ans[0] = query(1, n-1);
    ret[n-1] = ans[n-1], ret[0] = ans[0];
    have[ans[n-1]] = true, have[ans[0]] = true;
    int l = 1, r = n-2;
    while (l <= r) {
        if (ans[l-1] < ans[r+1]) {
            tem.push_back(r+1);
            ans[r] = query(0, r-1);
            if (ans[r] != ans[r+1]) {
                ret[r] = ans[r];
            }
            have[ans[r]] = true;
            if (l == r) {
                if (ans[r] > ans[l-1]) tem.push_back(r), tem.push_back(l-1);
                else tem.push_back(l-1), tem.push_back(r);
            }
            r--;
        }
        else {
            tem.push_back(l-1);
            ans[l] = query(l+1, n-1);
            if (ans[l] != ans[l-1]) {
                ret[l] = ans[l];
            }
            have[ans[l]] = true;
            if (l == r) {
                if (ans[r+1] > ans[l]) tem.push_back(r+1), tem.push_back(l);
                else tem.push_back(l), tem.push_back(r+1);
            }
            l++;
        }
    }
    int tp = n-1;
    for (int v : tem) {
        if (ret[v] != -1) continue;
        while (have[tp]) tp--;
        ret[v] = tp;
        have[tp] = true;
    }
    return ret;
}