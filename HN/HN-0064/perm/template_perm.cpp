#include "perm.h"
#include<bits/stdc++.h>
#define int long long
#define mp make_pair
#define pb push_back
#define fi first
#define se second
const int N = 5e5 + 10, mod = 998244353;
using namespace std;

int c, t;
int a[N], tag[N], w[N];
struct S{
    int id, l, r;
}ts[N];

bool cmp(S u, S v){
    if(u.l == v.l) return u.r < v.r;
    return u.l < v.l;
}
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    for(int i = 0; i < n; i++) a[i] = -1, ts[i] = {0, 0, 0}, tag[i] = -1;
    int l = 0, r = n - 1, tot = 0;
    while(l <= r){
        int mid = (l + r >> 1);
        if(query(0, mid) == 0) r = mid - 1;
        else l = mid + 1;
    }
    int ls = l, rs = l;a[0] = l;tag[l] = 1;
    for(int i = 1; i < n; i++){
        int w = query(ls, rs);
        if(w < i){
            if(query(1, rs) >= i){
                l = 0, r = ls - 1;
                while(l <= r){
                    int mid = (l + r >> 1);
                    if(query(mid, rs) >= i) r = mid - 1;
                    else l = mid + 1;
                }
                a[i] = l;ls = min(ls, l);tag[l] = 1;
            }
            else{
                l = rs + 1, r = n - 1;
                while(l <= r){
                    int mid = (l + r >> 1);
                    if(query(ls, mid) >= i) r = mid - 1;
                    else l = mid + 1;
                }
                a[i] = l;rs = min(rs, l);tag[l] = 1;
            }
        }
        else ts[++tot] = {i, ls, rs};
    }
    sort(ts + 1, ts + tot + 1, cmp);
    l = 0;
    for(int i = 1; i <= tot; i++){
        while(l < ts[i].l) l++;
        while(tag[l] != -1 && l <= ts[i].r) l++;
        tag[l] = 1;a[ts[i].id] = l;
    }
    for(int i = 0; i < n; i++) w[a[i]] = i;
    vector<int> ans;
    for(int i = 0; i < n; i++) ans.pb(w[i]);
    return ans;
}
