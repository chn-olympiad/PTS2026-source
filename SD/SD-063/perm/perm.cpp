#include "perm.h"
#include <map>
#include <set>
#include <vector>
#include <utility>
#include <iostream>
#include <cassert>
using namespace std;
int c, t;
void init(int c, int t) {
	::c = c;
	::t = t;
    return;
}
map<pair<int, int>, int> res;
inline int Q(int l, int r) {
    if (res.find({l, r}) != res.end()) return res[ {l, r}];
    return res[ {l, r}] = query(l - 1, r - 1);
}
vector<int> solveB(int n) {
	vector<int> ans(n, 0);
    int zpos, lpos, rpos;
    for (int i = 1; i <= n; i++) {
        if (Q(i, n) == 0) {
            zpos = lpos = rpos = i - 1;
            break;
        }
    }
    for (int i = 1; i < n; ) {
        if (Q(1, rpos) > i) {
            int tmp = Q(--lpos, n);
            ans[lpos - 1] = i;
            for (int j = i + 1; j < tmp; j++) ans[++rpos - 1] = j;
            i = tmp;
            
        } else {
            int tmp = Q(1, ++rpos);
            ans[rpos - 1] = i;
            for (int j = i + 1; j < tmp; j++) ans[--lpos - 1] = j;
            i = tmp;
        }
	}
	return ans;
}
std::vector<int> perm(int n) {
    vector<int> ans(n, 0);
    set<int> free;
    res.clear();
    for (int i = 1; i <= n; i++) free.insert(i - 1);
    int zpos, lpos, rpos;
    if (c == 13 || c == 14) {
    	ans = solveB(n);
    	goto RET;
	}
    for (int i = 1; i <= n; i++) {
        if (Q(i, i) == 1) {
            zpos = lpos = rpos = i;
            free.erase(i - 1);
            break;
        }
    }
    for (int i = 1; i < n; ) {
        if (Q(1, rpos) > i) {
            int l = 1, r = lpos - 1;
            while (l < r) {
                int mid = (l + r + 1) >> 1;
                if (Q(mid, rpos) > i) l = mid;
                else r = mid - 1;
            }
            lpos = l;
            int tmp = Q(lpos, rpos);
            for (int j = i; j < tmp; j++) {
                auto it = free.lower_bound(lpos - 1);
                assert(it != free.end());
                ans[*it] = j;
                free.erase(it);
            }
            i = tmp;
            
        } else {
            int l = rpos + 1, r = n;
            while (l < r) {
                int mid = (l + r) >> 1;
                if (Q(lpos, mid) > i) r = mid;
                else l = mid + 1;
            }
            rpos = r;
            int tmp = Q(lpos, rpos);
            for (int j = i; j < tmp; j++) {
                auto it = prev(free.upper_bound(rpos - 1));
                assert(it != free.end());
                ans[*it] = j;
                free.erase(it);
            }
            i = tmp;
        }
    }
    RET:return ans;
}
