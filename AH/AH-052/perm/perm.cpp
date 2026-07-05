//exam: perm.cpp

//#include <iostream> // only for test
#include "perm.h"   // it has already included "vector"
using namespace std;

int C, T;

void init(int c, int t) {
    C = c, T = t;
}

int find0(int n) { // find the position of zero

    int l = 0, r = n - 1, res;

    while(l <= r) {

        int mid = (l + r) >> 1;

        if(query(l, mid) > 0) { // zero is in the segment
            res = mid;
            r = mid - 1;
        } else { // zero is in another segment
            l = mid + 1;
        }
    }

    return res;
}

vector<int> permA(int n) { // Special Case A

    vector<int> ans(n, 0);
    int l = 1, r = n - 1, mex;

    for(int i = 1; i < n - 1; i++) {

        mex = query(0, i);

        if(mex == l) { // mex hasn't changed

            ans[i] = r;
            r--;
        } else {  // mex has changed

            int pos = i - 1;

            ans[i] = l;
            l++;

            while(mex > l) {

                ans[pos] = l;
                pos--, l++, r++;
            }
        }
    }

    ans[n - 1] = mex;

    return ans;
}

vector<int> permB(int n) { // Special Case B

    vector<int> ans(n, 0);
    int pos = find0(n), ml = query(0, pos) - 1;

    ans[pos] = 0;

    int idx = 1, l = pos - 1, r = pos + 1;
    while(idx <= ml) {
        ans[l] = idx;
        idx++, l--;
    }
    while(r < n) {
        ans[r] = idx;
        idx++, r++;
    }
    while(l >= 0) {
        ans[l] = idx;
        idx++, l--;
    }

    return ans;
}

vector<int> permS(int n) { // for small tests

    vector<int> ans(n, 0);
    int pos0 = find0(n);
    int l = pos0, r = pos0, mex = 1;

    while(mex < n) {

        int dl, dr;
        int pos;

        if(query(0, r) > mex) {  // included mex add one

            dl = 0 ,dr = l - 1;

            while(dl <= dr) {
                int mid = (dl + dr) >> 1;
                if(query(mid, r) > mex) {
                    pos = mid;
                    dl = mid + 1;
                } else {
                    dr = mid - 1;
                }
            }

            l = pos;
        } else {  // another included mex add one

            dl = r + 1, dr = n;

            while(dl <= dr) {
                int mid = (dl + dr) >> 1;
                if(query(l, mid) > mex) {
                    pos = mid;
                    dr = mid - 1;
                } else {
                    dl = mid + 1;
                }
            }

            r = pos;
        }

        ans[pos] = mex;
        mex = query(l, r);

        int idx = l + 1, t = ans[pos] + 1;
        while(t < mex) {
            if(ans[idx] == 0 && idx != pos0) {
                ans[idx] = t;
                t++;
            }
            idx++;
        }

        /*for(int j = 0; j < n; j++) {
            cout << ans[j] << " ";
        }
        cout << endl;*/
    }

    return ans;
}

vector<int> perm(int n) {

    if(C == 9 || C == 10) { // case A
        return permA(n);
    } else if(C == 11 || C == 12) { // case B
        return permB(n);
    } else { // for small tests
        return permS(n);
    }

    return vector<int>{4, 2, 5, 3, 0, 1};
}
