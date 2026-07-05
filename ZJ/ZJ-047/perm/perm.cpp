#include "perm.h"
#include<bits/stdc++.h>
using namespace std; 

namespace Main {

#define ld long double
#define all(x) begin(x), end(x) 
#define rep(i, l, r) for(int i(l), END##i(r); i <= END##i; ++ i) 
#define per(i, r, l) for(int i(r), END##i(l); i >= END##i; -- i) 

template<class T>
inline void cmin(T& x, const T& y) { x = min(x, y); } 
template<class T>
inline void cmax(T& x, const T& y) { x = max(x, y); } 

const int N = 3e4 + 10; 

int tstid; 
int n; 
pair<int, int> rg[N]; 
vector<int>ans; 
int recl[N]; 

int get_p0() {
    int l = -1, r = n, mid = 0; 
    while (l + 1 < r) {
        mid = (l + r) >> 1; 
        if ((~recl[mid]) ? recl[mid] : (recl[mid] = query(0, mid))) 
            r = mid; 
        else l = mid; 
    } 
    return r; 
}

vector<int> ERoRain() {
    fill(rg, rg + n, make_pair(-1, -1)); 
    ans.resize(n); 
    fill(all(ans), -1); 
    fill(recl, recl + n, -1); 

    int p0 = 0; 
    if (tstid != 9 && tstid != 10) 
        p0 = get_p0(); 
    ans[p0] = 0; 
    // fprintf (stderr, "set ans[%d] = %d\n", p0, ans[p0]); 
    
    int L = p0, R = p0; 
    int nwmex = 1; 
    while (nwmex ^ n) {
        int sl = nwmex; 
        if (L > 0) 
            sl = (~recl[R]) ? recl[R] : (recl[R] = query(0, R)); 
        if (sl ^ nwmex) { 
            if (tstid == 13 || tstid == 14) {
                int l = -1, r = L, mid = 0, tmpr; 
                while (l + 1 < r) {
                    mid = (l + r) >> 1; 
                    tmpr = query(mid, R); 
                    if (tmpr == nwmex) 
                        r = mid; 
                    else l = mid, sl = tmpr; 
                } 
                L = l; 
            } else while ((sl = query(-- L, R)) == nwmex); 

            ans[L] = nwmex; 
            // fprintf (stderr, "set ans[%d] = %d\n", L, ans[L]); 
            rep(i, nwmex + 1, sl - 1) 
                rg[i] = { L, R }; 
            nwmex = sl; 
        } else {
            if (tstid == 13 || tstid == 14) {
                int l = R, r = n, mid = 0, tmpr; 
                while (l + 1 < r) {
                    mid = (l + r) >> 1; 
                    tmpr = query(L, mid); 
                    if (tmpr == nwmex) 
                        l = mid; 
                    else r = mid, sl = tmpr; 
                } 
                R = r; 
            } else while ((sl = query(L, ++ R)) == nwmex); 
            ans[R] = nwmex; 
            // fprintf (stderr, "set ans[%d] = %d\n", R, ans[R]); 
            rep(i, nwmex + 1, sl - 1) 
                rg[i] = { L, R }; 
            nwmex = sl; 
        } 
    } 
 
    vector<pair<pair<int, int>, int> >vec; 
    rep(i, 0, n - 1) 
        if (~rg[i].first) 
            vec.emplace_back(rg[i], i); 
            // fprintf (stderr, "%d : %d %d\n", i, rg[i].first, rg[i].second); 
    sort(all(vec)); 
    set<pair<int, int> >st; 
    int pt = 0, sz = (int)(vec.size()) - 1;
    rep(i, 0, n - 1) {
        if (~ans[i]) continue; 
        while (pt <= sz && vec[pt].first.first <= i) 
            st.emplace(vec[pt].first.second, vec[pt].second), ++ pt; 
        // fprintf (stderr, "i = %d | pt = %d\n", i, pt); 
        assert(st.size()); 
        ans[i] = st.begin()->second; 
        st.erase(st.begin());
    } 

    return ans; 
}

}

void init(int c, int t) {
    Main::tstid = c; 
    return;
}

std::vector<int> perm(int n) {
    Main::n = n; 
    return Main::ERoRain();
}