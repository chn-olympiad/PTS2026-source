#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int _;
void init(int _, int t) {
    ::_ = _;
    ;
}
const int N = 4e5 + 5, P = 20090723;
#define ull unsigned long long
struct Node {
    ull key; int val;
};
struct Unordered_Map {
    int fir[P], nxt[N], del[N], tl, idx; Node val[N];   
    inline int& operator [] (ull key) {
        int u = key % P;
        for(int i = fir[u]; i; i = nxt[i]) if(val[i].key == key) {
            return val[i].val;
        }
        if(!fir[u]) del[++tl] = u;
        idx++, nxt[idx] = fir[u], fir[u] = idx, val[idx].key = key, val[idx].val = 0;
        return val[idx].val;
    }
    inline bool find(ull key) {
        int u = key % P;
        for(int i = fir[u]; i; i = nxt[i]) if(val[i].key == key) {
            return true;
        }
        return false;
    }
    inline void clear() {
        for(int i = 1; i <= tl; i++) {
            fir[del[i]] = 0;
        }
        tl = idx = 0;
    }
}mp;
int n;
inline int Query(int l, int r) {
    // cerr << l << ' ' << r << '\n';
    // assert(0 <= l && l <= r && r < n);
    ull key = 1ull * l * N + r;
    if(mp.find(key)) return mp[key];
    // cerr << l << ' ' << r << '\n';
    if(l == 0 && r == n - 1) return n;
    return mp[key] = query(l, r);
}
#define mid (l + r >> 1)
/*
vector<int> perm(int n) {
    ::n = n;
    int p0 = -1; mp.clear();
    if(_ == 9 || _ == 10) {
        p0 = 0;
    }
    else {
        int l = 0, r = n - 1;
        // cerr << l << ' ' << r << '\n';
        while(l <= r) {
            if(Query(0, mid)) p0 = mid, r = mid - 1;
            else l = mid + 1;
        }
        // cerr << "ok " << p0 << '\n';
    }
    vector<int> ans(n, -1);
    set<int> pos;
    int L = p0, R = p0, xl = Query(p0, n - 1), xr = Query(0, p0);
    ans[p0] = 0;
    if(_ == 13 || _ == 14) {
        auto findl = [&](int l, int r, int o) {
            int ret = -1;
            while(l <= r) {
                if(Query(mid, n - 1) > o) ret = mid, l = mid + 1;
                else r = mid - 1;
            }
            return ret;
        };
        auto findr = [&](int l, int r, int o) {
            int ret = -1;
            while(l <= r) {
                if(Query(0, mid) > o) ret = mid, r = mid - 1;
                else l = mid + 1;
            }
            return ret;
        };
        for(int i = 1; i < n; i++) {
            // cerr << i << ' ' << L << ' ' << R << ' ' << xl << ' ' << xr << '\n';
            if(xl == i) {
                int nl = findl(0, L - 1, i);
                while(L > nl) {
                    L--;
                    if(L > nl) pos.emplace(L);
                }
                ans[L] = i;
                // cerr << "ok " << L << ' ' << i << '\n';
                xl = Query(L, n - 1);
            }
            else if(xr == i) {
                int nr = findr(R + 1, n - 1, i);
                while(R < nr) {
                    R++;
                    if(R < nr) pos.emplace(R);
                }
                ans[R] = i;
                // cerr << "ok " << R << ' ' << i << '\n';
                xr = Query(0, R);
            }
            else {
                auto it = pos.begin();
                ans[*it] = i, pos.erase(it);
            }
        } 
    }
    else {
        for(int i = 1; i < n; i++) {
            if(xl == i) {
                while(xl == i) {
                    L--, xl = query(L, n - 1), pos.emplace(L);
                }
                auto it = pos.lower_bound(L);
                ans[L] = i, pos.erase(it);
            }
            else if(xr == i) {
                while(xr == i) {
                    R++, xr = query(0, R), pos.emplace(R);
                }
                auto it = pos.lower_bound(R);
                ans[R] = i, pos.erase(it);
            }
            else {
                auto it = pos.begin();
                ans[*it] = i, pos.erase(it);
            }
        }
    }
    return ans;
}
*/
vector<int> perm(int n) {
    mp.clear(), ::n = n;
    vector<int> ans(n, -1), ok(n, 0);
    int p0 = -1;
    for(int i = 1, lst = n, now; i < n; i++) {
        now = Query(i, n - 1);
        if(now < lst) {
            ans[i - 1] = now, ok[now] = 1, lst = now;
        }
        if(now == 0) {
            p0 = i - 1;
            break ;
        }
        if(i == n - 1) {
            p0 = n - 1, ans[n - 1] = 0, ok[0] = 1; break ;
        }
    }
    vector<pair<int, int> > num;
    for(int i = 0; i < n; i++) if(ans[i] != -1) num.emplace_back(ans[i], i);
    sort(num.begin(), num.end(), [&](pair<int, int> x, pair<int, int> y) {return x > y;});
    num.pop_back();
    int id = 0, L = p0, xx = Query(0, p0), R = p0;
    set<int> pos;
    // for(auto [v, p] : num) {
    //     cerr << v << ' ' << p << '\n';
    // }
    for(int i = 1; i < n; i++) {
        // cerr << i << ' ' << xx << '\n';
        if(ok[i]) {
            auto [v, p] = num.back();
            assert(v == i);
            num.pop_back();
            while(L > p) {
                L--; 
                if(L > p) pos.emplace(L);
            }
            continue ;
        }
        if(xx > i) {
            auto it = pos.begin(); ans[*it] = i, pos.erase(it);
            continue ;
        }
        if(xx == i) {
            while(xx == i) {
                R++, pos.emplace(R), xx = Query(0, R);
            }
            auto it = pos.lower_bound(R);
            ans[R] = i, pos.erase(it);
        }
    }
    // for(int i = 0; i < n; i++) cerr << ans[i] << ' ';cerr << '\n';
    return ans;
}