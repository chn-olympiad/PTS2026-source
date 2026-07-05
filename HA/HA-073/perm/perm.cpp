#include "perm.h"
#include <bits/stdc++.h>
#define mp make_pair
#define fi first
#define se second
using namespace std;
void init(int c, int t){
    return;
}
// 千万不要调用 query，要调用 mquery
map<pair<int, int>, int> ap;
int n;
int mquery(int l, int r){
    if(l == 0 && r == n - 1){
        return n;
    }
    if(ap.find(mp(l, r)) != ap.end()){
        return ap[mp(l, r)];
    }
    else{
        return ap[mp(l, r)] = query(l, r);
    }
}
std::vector<int> perm(int n){
    ::n = n;
    ap.clear();
    vector<int> v(n, -1);
    set<int> se;
    for(int i = 0; i < n; i ++){
        se.insert(se.end(), i);
    }
    // l, r 表示目前拓展到的区间，now 表示目前区间里的最大值
    int l, r, now = 0;
    for(int i = n - 1; i >= 0; i --){
        if(mquery(0, i) >= 1){
            l = r = i;
        }
        else{
            break;
        }
    }
    v[l] = 0;
    se.erase(l);
    while(now != n - 1){
        bool wh = (mquery(0, r) == now + 1);
        if(wh){
            // now + 1 位于右侧
            int p = r + 1;
            while(mquery(0, p) == now + 1){
                p ++;
            }
            assert(v[p] == -1);
            v[p] = now + 1;
            se.erase(p);
            r = p;
            now = now + 1;
            // check 一下 now + 1 是否在 l ~ r 中
            while(mquery(0, r) > now + 1 && mquery(l, n - 1) > now + 1){
                auto it = se.lower_bound(l);
                assert(v[*it] == -1);
                v[*it] = ++now;
                se.erase(it);
            }
        }
        else{
            // now + 1 位于左侧
            int p = l - 1;
            while(mquery(p, n - 1) == now + 1){
                p --;
            }
            assert(v[p] == -1);
            v[p] = now + 1;
            se.erase(p);
            l = p;
            now = now + 1;
            while(mquery(0, r) > now + 1 && mquery(l, n - 1) > now + 1){
                auto it = se.lower_bound(l);
                assert(v[*it] == -1);
                v[*it] = ++now;
                se.erase(it);
            }
        }
    }
    return v;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static