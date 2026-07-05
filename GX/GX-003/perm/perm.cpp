#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <bitset>
#include <vector>
#include "perm.h"
using namespace std;
typedef long long LL;

int query (int, int);

const int MAX_N = 30010;

int Case, n, xy_0, max_mex;
bitset<MAX_N> sures;
vector<int> ans;

void init (int c, int t) {
    Case = c;
}

int find_0 (int l, int r) {
    if(l == r) return l;
    int mid = (l+r)>>1;
    int o = query(l, mid);
    if(o == 0) return find_0(mid+1, r);
    return find_0(l, mid);
}

void update_left (int &L, int &R, int lmex) {
    if(L == 0) return;
    while(L > 0) {
        -- L;
        int qu = query(L, R);
        if(qu > max_mex) {
            for(int i = 0, j = L; i <= qu-1-max_mex; i ++) {
                while(ans[j] != -1) ++ j;
                ans[j] = max_mex+i;
                sures[max_mex+i] = 1;
            }
            max_mex = qu;
            if(qu == lmex) return;
        }
    }
}

void update_right (int &L, int &R, int rmex) {
    if(R == n-1) return;
    while(R < n-1) {
        ++ R;
        int qu = query(L, R);
        if(qu > max_mex) {
            for(int i = 0, j = R; i <= qu-1-max_mex; i ++) {
                while(ans[j] != -1) -- j;
                ans[j] = max_mex+i;
                sures[max_mex+i] = 1;
            }
            max_mex = qu;
            if(qu == rmex) return;
        }
    }
}

void last_upt () {
    vector<int> sheng_xy;
    vector<int> sheng_num;
    for(int i = 0; i <= n-1; i ++) {
        if(ans[i] == -1) {
            sheng_xy.push_back(i);
            //printf("sheng_xy -> i = %d\n",i);
        }
        if(sures[i] == 0) {
            sheng_num.push_back(i);
            //printf("sheng_num -> i = %d\n",i);
        }
    }
    for(int i = 0; i < int(sheng_xy.size()); i ++) {
        ans[sheng_xy[i]] = sheng_num[i];
    }
}

namespace try_1 {
    void run () {
        int L = xy_0, R = xy_0;
        max_mex = 1;
        if(xy_0 == 0) {
            update_right(L, R, n);
        }
        else if(xy_0 == n-1) {
            update_left(L, R, n);
        }
        else {
            int q_s = query(xy_0, n-1);
            if(q_s == 1) {
                while(L > 0 || R < n-1) {
                    q_s = query(0, R);
                    update_left(L, R, q_s);
                    if(L == 0 && R == n-1) break;
                    q_s = query(L, n-1);
                    update_right(L, R, q_s);
                }
            }
            else {
                while(L > 0 || R < n-1) {
                    q_s = query(L, n-1);
                    update_right(L, R, q_s);
                    if(L == 0 && R == n-1) break;
                    q_s = query(0, R);
                    update_left(L, R, q_s);
                }
            }
        }
        last_upt();
    }
}

namespace try_2 {

    void teng_kong (int &L, int &mexL, int &kong) {
        -- L;
        ++ kong;
        int qu = query(L, n-1);
        if(qu > mexL) {
            for(int i = 0, j = L; i <= qu-1-mexL; i ++) {
                while(ans[j] != -1) ++ j;
                ans[j] = mexL+i;
                sures[mexL+i] = 1;
            }
            mexL = qu;
        }
    }

    void run () {
        int L = xy_0, R = xy_0, mexR = query(0, xy_0), mexL = query(xy_0, n-1);
        int kong = 0;
        while(R < n-1) {
            ++ R;
            ++ kong;
            int qu = query(0, R);
            if(qu > mexR) {
                if(kong < qu-mexR) {
                    while(true) {
                        teng_kong(L, mexL, kong);
                        if(kong == qu-mexR) break;
                    }
                }
                for(int i = 0, j = R; i <= qu-1-mexR; i ++) {
                    while(ans[j] != -1) -- j;
                    ans[j] = mexR+i;
                    sures[mexR+i] = 1;
                }
                mexR = qu;
            }
        }
        if(L > 0) update_left(L, R, n);
        last_upt();
    }
}

vector<int> perm (int N_) {
    n = N_;
    sures.reset();
    xy_0 = find_0(0, n-1);
    //printf("n = %d  xy_0 = %d\n",n,xy_0);
    sures[0] = 1;
    ans.clear();
    ans.resize(n);
    for(int i = 0; i <= n-1; i ++) {
        ans[i] = -1;
    }
    ans[xy_0] = 0;
    max_mex = 1;
    try_1::run();
    //for(int i = 0; i < int(ans.size()); i ++) printf("ans[%d] = %d\n",i,ans[i]);
    return ans;
}

/*
0 2
12
1 2 3 4 5 6 7 8 9 0 11 10
13
2 3 4 5 6 1 0 9 8 7 10 12 11
*/

/*
0 2
13
11 9 7 5 3 1 0 2 4 6 8 10 12
9
8 6 4 2 0 1 3 5 7
*/
