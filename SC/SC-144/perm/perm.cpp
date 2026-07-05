#include "perm.h"
#include <cstdio>
const int N = 30005;
int sid, T;
void init(int c, int t) {
    sid = c;
    T = t;
    return;
}
std::vector < int > ans, s;
int mex1[N], mex2[N];
std::vector<int> perm(int n) {
    ans.clear();
    ans.shrink_to_fit();
    int x0 = n;
    for(int i = n - 2; i >= 0; i--) {
        mex1[i] = query(0, i);
        if(mex1[i] == 0) {
            x0 = i + 1;
            break;
        }
    }
    if(x0 == n) x0 = 0;
    // fprintf(stderr, "%d\n", x0);
    mex2[0] = mex1[n - 1] = n;
    for(int i = 1; i <= x0; i++) mex2[i] = query(i, n - 1);
    ans.resize(n);
    s.clear();
    ans[x0] = 0;
    int l = x0, r = x0;
    int freenum = 0;
    for(int i = 1; i < n; i++) {
        // printf("%d : %d %d  %d %d\n", i, mex1[r], mex2[l], l, r);
        if(mex1[r] > i && mex2[l] > i) {
            int t = s[freenum - 1];
            freenum--;
            s.pop_back();
            ans[t] = i;
            continue;
        }
        if(mex1[r] > i) {
            l--;
            while(mex2[l] <= i) {
                s.push_back(l);
                freenum++;
                l--;
            }
            // fprintf(stderr, "%d : %d\n", i, l);
            ans[l] = i;
        } else {
            r++;
            while(mex1[r] <= i) {
                s.push_back(r);
                freenum++;
                r++;
            }
            ans[r] = i;
        }
    }
    // fprintf(stderr, "asdf\n");
    // for(int i : ans) printf("%d ", i);
    // puts("");
    return ans;
}
