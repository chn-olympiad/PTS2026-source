#include <algorithm>
#include <iostream>
#include <climits>
#include <cstring>
#include <stdio.h>
#include <vector>
#include <cmath>
#include "perm.h"
#include <map>
#define ll long long   
#define pb push_back
#define P pair <int, int>
#define fi first
#define se second

using namespace std;
const int N = 3e4 + 9;
int a[N];
vector <int> vec, ans;
map <P, int> mp;

int query(int l, int r);
inline int Query(int l, int r) {
    if (mp.count({l, r}))
        return mp[{l, r}];
    mp[{l, r}] = query(l - 1, r - 1);
    return mp[{l, r}];
}

int pos0, flag, flag2;
void init(int c, int T) {
    if (c == 9 || c == 10)
        flag = -1;
    if (c == 11 || c == 12)
        flag2 = -1;
    return void();
}

inline void getpos(int l, int r) {
    if (l == r) {
        pos0 = l;
        return void();
    }
    int mid = l + r >> 1;
    if (Query(l, mid) > 0) getpos(l, mid);
    else getpos(mid + 1, r);
}
std::vector<int> perm(int n) {
    mp.clear();
    if (flag) pos0 = 1;
    else getpos(1, n);
    for (int i = 1; i <= n; i ++)
        a[i] = 0;
    
    int l, r, now = 1, op = -1;
    l = r = pos0;

    //op:0 go right, 1 go left, xor 1 every moment
    vec.clear(); ans.clear();
    for (int i = 1; i < n; i ++) {
        if (now > i) continue;
        now = i;

        op = -1;
        if (l == 1) op = 0;
        if (r == n) op = 1;
        if (op == -1) {
            if (Query(1, r) > now)
                op = 1;
            else op = 0;
        }
        if (flag2) {
            if (op == 1) {
                l --;
                a[l] = i;
            }else {
                r ++;
                a[r] = i;
            }
            continue;
        }
        if (op == 0) {
            while (1) {
                r ++;
                vec.pb(r);
                int x = Query(l, r);
                if (x > now) {
                    for (int j = now; j < x; j ++) {
                        a[vec[vec.size() - 1]] = j;
                        vec.pop_back();
                    }
                    now = x;
                    break;
                }
            }
        }else {
            while (1) {
                l --;
                vec.pb(l);
                int x = Query(l, r);
                if (x > now) {
                    for (int j = now; j < x; j ++) {
                        a[vec[vec.size() - 1]] = j;
                        vec.pop_back();
                    }
                    now = x;
                    break;
                }
            }
        }
    }

    ans.clear();
    for (int i = 1; i <= n; i ++)
        ans.pb(a[i]);
    return ans;
} 
/*
9 4 1 5 8 2 0 3 7 6 
9 4 1 2 5 7 0 8 6 3
*/