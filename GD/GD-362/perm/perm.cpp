#include<bits/stdc++.h>
#include "perm.h"
#define mem(a, v) memset(a, v, sizeof(a))

using namespace std;

const int maxn = 3e4 + 10;

int c;
int val[maxn], res[maxn];
set<int> st;
vector<int> tmp;
map<int, int> buf[maxn];

void init(int c, int t){
    ::c = c;
}

std::vector<int> perm(int n){
    int pl = -1, pr = -1;
    st.clear(), tmp.clear();
    for (int i = 1; i <= n; i++){
        st.insert(i), buf[i].clear();
    }
    const bool f = c >= 9 && c <= 10;
    if (f){
        for (int i = 2; i <= n; i++){
            val[i] = query(0, i - 1);
        }
        pl = 1;
    }else{
        for (int i = 1; i <= n; i++){
            query(i - 1, i - 1) && (pl = i);
        }
    }
    res[pl] = 0, st.erase(pl);
    if (f || pl < n && (buf[pl][n] = query(pl - 1, n - 1)) > 1){
        int l = pl + 1, r = n;
        while (l < r){
            const int mid = l + r >> 1;
            (!f ? buf[pl].count(mid) ? buf[pl][mid] : buf[pl][mid] = query(pl - 1, mid - 1) : val[mid]) > 1 ? r = mid : l = mid + 1;
        }
        res[pr = l] = 1, st.erase(l);
    }else{
        int l = 1, r = pl - 1;
        while (l < r){
            const int mid = l + r + 1 >> 1;
            (buf[mid].count(pl) ? buf[mid][pl] : buf[mid][pl] = query(mid - 1, pl - 1)) > 1 ? l = mid : r = mid - 1;
        }
        res[pr = l] = 1, st.erase(pr), swap(pl, pr);
    }
    for (int i = 2; i < n; i++){
        if ((!f ? buf[pl].count(pr) ? buf[pl][pr] : buf[pl][pr] = query(pl - 1, pr - 1) : val[pr]) > i){
            const int p = *st.lower_bound(pl + 1);
            res[p] = i, st.erase(p);
        }else if (f || (buf[pl].count(n) ? buf[pl][n] : buf[pl][n] = query(pl - 1, n - 1)) > i){
            int l = pr + 1, r = n;
            while (l < r){
                const int mid = l + r >> 1;
                (!f ? buf[pl].count(mid) ? buf[pl][mid] : buf[pl][mid] = query(pl - 1, mid - 1) : val[mid]) > i ? r = mid : l = mid + 1;
            }
            res[pr = l] = i, st.erase(l);
        }else{
            int l = 1, r = pl - 1;
            while (l < r){
                const int mid = l + r + 1 >> 1;
                (buf[mid].count(pr) ? buf[mid][pr] : buf[mid][pr] = query(mid - 1, pr - 1)) > i ? l = mid : r = mid - 1;
            }
            res[pl = l] = i, st.erase(l);
        }
    }
    for (int i = 1; i <= n; i++){
        tmp.push_back(res[i]);
    }
    return tmp;
}