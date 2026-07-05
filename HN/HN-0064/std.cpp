#include "perm.h"
#include<bits/stdc++.h>
const int N = 5e5 + 10, mod = 998244353;
using namespace std;

int c, t;
int a[N], tag[N], w[N];
struct S{
    int id, l, r, len;
}ts[N];

bool cmp(S u, S v){
    if(u.l == v.l && u.len == v.len) return u.r < v.r;
    else if(u.len == v.len) return u.l < v.l;
    return u.len < v.len;
}
void init(int c, int t) {
    c = c;
    return;
}
std::vector<int> perm(int n) {
    for(int i = 0; i < n; i++) a[i] = -1, ts[i] = {0, 0, 0, 0}, tag[i] = -1, w[i] = -1;
    int l = 0, r = n - 1, tot = 0;
    if(c == 11 || c == 12) l = 0;
    else{
        while(l <= r){
            int mid = (l + r >> 1);
            if(query(0, mid) > 0) r = mid - 1;
            else l = mid + 1;
        }
    }
    int ls = l, rs = l;a[0] = l;tag[l] = 1;
    int wt = 0;
    for(int i = 1; i < n; i++){
        if(wt <= i){
            if(ls != 0 && query(0, rs) > i){
                l = 0, r = ls - 1;
                while(l <= r){
                    int mid = (l + r >> 1);
                    if(query(mid, rs) > i) l = mid + 1;
                    else r = mid - 1;
                }
                a[i] = r;ls = min(ls, r);wt = query(ls, rs);tag[r] = 1;
            }
            else{
                l = rs + 1, r = n - 1;
                while(l <= r){
                    int mid = (l + r >> 1);
                    if(query(ls, mid) > i) r = mid - 1;
                    else l = mid + 1;
                }
                a[i] = l;rs = max(rs, l);wt = query(ls, rs);tag[l] = 1;
            }
        }
        else ts[++tot] = {i, ls, rs, rs - ls + 1};
    }
    sort(ts + 1, ts + tot + 1, cmp);
    for(int i = 0; i < n; i++) w[a[i]] = i;int res = 0;
    for(int i = 0; i < n; i++) if(w[i] == -1) res++;
    for(int i = 1; i <= tot; i++){
        for(int d = ts[i].l; d <= ts[i].r; d++) if(tag[d] == -1){tag[d] = 1, a[ts[i].id] = d;break;}
    }
    for(int i = 0; i < n; i++) w[a[i]] = i;
    vector<int> ans;
    for(int i = 0; i < n; i++) ans.push_back(w[i]);
    return ans;
}
/*
0 2
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50
100
80 79 50 5 83 91 39 28 85 95 30 59 35 18 55 0 15 68 9 4 48 81 14 75 89 23 37 19 52 57 40 62 38 51 13 54 71 76 12 60 44 25 24 78 21 97 8 43 67 45 11 2 32 46 36 6 58 47 3 53 20 99 88 66 42 10 87 49 73 65 93 41 29 72 98 16 84 17 90 31 92 27 63 74 70 69 82 34 22 33 56 1 77 96 61 26 7 86 94 64
*/