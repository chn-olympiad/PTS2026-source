#include "perm.h"

#include <bits/stdc++.h>

extern int query(int l, int r);

namespace zj049 {
    using namespace std;

    int c;
    int n;

    namespace S1 {
        int v[20][20];
        int Q(int l, int r){
            return v[l][r];
        }
        vector<int> sol1(){
            for (int l = 0; l < n; ++l)
                for (int r = l; r < n; ++r)v[l][r] = query(l, r);
            vector<int> a(n, -1), p(n, -1);
            a[0] = Q(1, n - 1), a[n - 1] = Q(0, n - 2);
            p[a[0]] = 0, p[a[n - 1]] = n - 1;
            if (a[0] && a[n - 1]){
                int l = 0, r = n - 1;
                while (l < r){
                    int M = l + r >> 1;
                    if (Q(l, M))r = M;
                    else l = M + 1;
                }
                p[0] = l, a[l] = 0;
            }
            int mn = p[0], mx = p[0];
            set<int> rem;
            for (int i = 0; i < n; ++i)if (a[i] == -1)rem.emplace_hint(rem.end(), i);
            for (int v = 0; v < n; ++v){
                if (p[v] != -1){
                    mn = min(mn, p[v]);
                    mx = max(mx, p[v]);
                    // clog << v << " at " << p[v] << endl;
                    continue;
                }
                if (Q(mn, mx) > v){ // in (mn,mx)
                    auto L = rem.lower_bound(mn), R = rem.lower_bound(mx);
                    assert(L != R);
                    p[v] = *L;
                    a[*L] = v;
                    rem.erase(L);
                    // clog << v << " in (" << mn << "," << mx << "), selected " << *L << endl;
                } else if (Q(mn, n - 1) == v){ // in [0,mn)
                    int L = 0, R = mn - 1;
                    assert(L <= R);
                    while (L < R){
                        int M = L + R >> 1;
                        if (Q(M + 1, mx) == v)R = M;
                        else L = M + 1;
                    }
                    p[v] = L;
                    a[L] = v;
                    mn = L;
                    rem.erase(L);
                    // clog << "<" << v << " at " << p[v] << endl;
                } else { // in (mx,n-1]
                    int L = mx + 1, R = n - 1;
                    assert(L <= R);
                    while (L < R){
                        int M = L + R >> 1;
                        if (Q(mn, M) == v)L = M + 1;
                        else R = M;
                    }
                    p[v] = L;
                    a[L] = v;
                    mx = L;
                    rem.erase(L);
                    // clog << ">" << v << " at " << p[v] << endl;
                }
            }
            return a;
        }
    }

    namespace S2 {
        vector<int> sol2(){
            vector<int> a(n, -1), p(n, -1);
            p[0] = a[0] = 0;
            int mx = 0, vmnmx = 1; // vmnmx = query(0, mx)
            set<int> rem;
            for (int i = 0; i < n; ++i)if (a[i] == -1)rem.emplace_hint(rem.end(), i);
            for (int v = 1; v < n; ++v){
                if (vmnmx > v){
                    auto L = rem.begin();
                    assert(L != rem.end() && *L > 0 && *L < mx);
                    p[v] = *L;
                    a[*L] = v;
                    rem.erase(*L);
                    // clog << v << " in (" << 0 << "," << mx << "), selected " << *L << endl;
                } else { // in (mx,n-1]
                    do {
                        assert(mx < n - 1);
                        ++mx;
                    } while ((vmnmx = query(0, mx)) == v);
                    p[v] = mx;
                    a[mx] = v;
                    rem.erase(mx);
                    // clog << ">" << v << " at " << mx << endl;
                }
            }
            return a;
        }
    }

    namespace S3 {
        enum class tri {
            NA,
            L,
            R
        };
        vector<int> sol3(){
            vector<int> a(n, -1);
            vector<tri> st(n, tri::NA);
            int l = 0, r = n - 1;
            while (l < r){
                int M = l + r >> 1;
                int x = query(l, M);
                if (x)/*st[x] = tri::R, */r = M;
                else l = M + 1;
            }
            a[l] = 0;
            int mn = l, mx = l;
            for (int v = 1; v < n; ++v){
                if (st[v] == tri::R)a[++mx] = v;
                else if (mn && query(mn - 1, mx) > v)a[--mn] = v;
                else assert(mx < n - 1), a[++mx] = v;
            }
            return a;
        }
    }

    namespace S4 {
        enum class tri {
            NA,
            L,
            R
        };
        vector<int> a, p;
        vector<map<int, int> > mm;
        int Q(int l, int r){
            auto it = mm[l].lower_bound(r);
            if (it == mm[l].end() || it->first != r){
                int v = query(l, r);
                mm[l].emplace_hint(it, r, v);
                return v;
            }
            return it->second;
        }
        bool hasmm(int l, int r){
            auto it = mm[l].lower_bound(r);
            if (it == mm[l].end() || it->first != r)return 0;
            return 1;
        }
        int at(int l, int r){
            return mm[l].at(r);
        }
        void S(int l, int r, int v){
            auto it = mm[l].lower_bound(r);
            if (it == mm[l].end() || it->first != r){
                mm[l].emplace_hint(it, r, v);
                return;
            }
            assert(it->second == v);
        }
        vector<int> sol4(){
            a.assign(n, -1), p.assign(n, -1);
            mm.resize(n);
            for (int i = 0; i < n; ++i)mm[i].clear();
            S(0, n - 1, n);
            a[0] = Q(1, n - 1), a[n - 1] = Q(0, n - 2);
            p[a[0]] = 0, p[a[n - 1]] = n - 1;
            vector<tri> st(n + 1, tri::NA);
            if (a[0] && a[n - 1]){
                int l = 0, r = n - 1;
                while (l < r){
                    int M = l + r >> 1;
                    if (Q(l, M))/*st[Q(l, M)] = tri::R, */S(M + 1, r, 0), r = M;
                    else l = M + 1;
                }
                p[0] = l, a[l] = 0;
            }
            for (int i = 0; i < n; ++i)S(i, i, i == p[0]);
            int mn = p[0], mx = p[0];
            set<int> rem;
            for (int i = 0; i < n; ++i)if (a[i] == -1)rem.emplace_hint(rem.end(), i);
            bool rndm = c >= 13 && c <= 14;
            for (int v = 0; v < n; ++v){
                if (p[v] != -1){
                    mn = min(mn, p[v]);
                    mx = max(mx, p[v]);
                    continue;
                }
                auto L = rem.lower_bound(mn), R = rem.lower_bound(mx);
                if (L != R && Q(mn, mx) > v){ // in (mn,mx)
                    p[v] = *L;
                    a[*L] = v;
                    rem.erase(L);
                } else {
                    auto chkL = [&]{ // in [0,mn)
                        if (rndm){
                            int L = 0, R = mn - 1;
                            assert(L <= R);
                            while (L < R){
                                int M = L + R >> 1;
                                if (Q(M + 1, mx) == v)R = M;
                                else L = M + 1;
                            }
                            p[v] = L;
                            a[L] = v;
                            mn = L;
                        } else {
                            do {
                                assert(mn > 0);
                                --mn;
                            } while (Q(mn, mx) == v);
                            p[v] = mn;
                            a[mn] = v;
                        }
                        rem.erase(mn);
                        assert(mm[mn].count(mx));
                    };
                    auto chkR = [&]{ // in (mx,n-1]
                        if (rndm){
                            int L = mx + 1, R = n - 1;
                            assert(L <= R);
                            while (L < R){
                                int M = L + R >> 1;
                                if (Q(mn, M) == v)L = M + 1;
                                else R = M;
                            }
                            p[v] = L;
                            a[L] = v;
                            mx = L;
                        } else {
                            do {
                                assert(mx < n - 1);
                                ++mx;
                            } while (Q(mn, mx) == v);
                            p[v] = mx;
                            a[mx] = v;
                        }
                        rem.erase(mx);
                        assert(mm[mn].count(mx));
                    };
                    if (*rem.rbegin() < mx)chkL();
                    else if (*rem.begin() > mn)chkR();
                    else if (hasmm(mn, n - 1))at(mn, n - 1) == v? chkL() : chkR();
                    else if (hasmm(0, mx))at(0, mx) == v? chkR() : chkL();
                    else if (st[v] == tri::L)chkL();
                    else if (st[v] == tri::R)chkR();
                    else if (Q(mn, n - 1) == v)chkL();
                    else chkR();
                }
            }
            return a;
        }
    }

    vector<int> perm(){
        if (c >= 1 && c <= 3)return S1::sol1(); // 1,2,3    15pts   sam1,sam3
        if (c == 9 || c == 10)return S2::sol2(); // 9,10     10pts   sam5
        if (c == 11 || c == 12)return S3::sol3(); // 11,12    10pts*0.75   sam6
        // if (c == 13 || c == 14)
            return S4::sol4(); // 13,14  10pts   sam7
                          // 4~8   25pts*(>=0.8)   sam2
                          // 15~20   30pts*(>=0.5)   sam2
        // return S5::sol5();
    }

}

void init(int c, int t) {
    zj049::c = c;
}
std::vector<int> perm(int n) {
    zj049::n = n;
    return zj049::perm();
}
