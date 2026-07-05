#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef pair<int, int> pii;
const int N = 3e4 + 5;
int p[N];
set<int> emt;
map<pii, int> bup;
void init(int c, int T){
    return;
}
int myquery(int l, int r){
    if(bup.count({l, r})) return bup[{l, r}];
    return bup[{l, r}] = query(l, r);
}
vector<int> perm(int n){
    bup.clear();
    emt.clear();
    for(int i = 0; i < n; ++i){
        if(myquery(i, i) == 1){
            p[0] = i;
            break;
        }
    }
    int l = p[0], r = p[0], a = 1;
    while(a < n){
        // cout << l << ' ' << r << ' ' << a << '\n';
        if(myquery(0, r) > a){
            // to_left
            int pl = 0, pr = l - 1;
            while(pl < pr){
                int mid = (pl + pr + 1) >> 1;
                if(myquery(mid, r) > a) pl = mid;
                else pr = mid - 1;
            }
            for(int i = pl + 1; i < l; ++i) emt.insert(i);
            int newa = myquery(pl, r);
            p[a] = pl;
            for(int i = a + 1; i < newa; ++i){
                p[i] = *emt.begin();
                emt.erase(p[i]);
            }
            a = newa, l = pl;
        }
        else{
            // to_right
            int pl = r + 1, pr = n - 1;
            while(pl < pr){
                int mid = (pl + pr) >> 1;
                if(myquery(l, mid) > a) pr = mid;
                else pl = mid + 1;
            }
            for(int i = r + 1; i < pr; ++i) emt.insert(i);
            int newa = myquery(l, pr);
            p[a] = pr;
            for(int i = a + 1; i < newa; ++i){
                p[i] = *emt.begin();
                emt.erase(p[i]);
            }
            a = newa, r = pr;
        }
    }
    vector<int> ret(n);
    for(int i = 0; i < n; ++i) ret[p[i]] = i;
    // for(int x : ret) cout << x << ' ';
    // cout << '\n';
    return ret;
}