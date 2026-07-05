#include "starmap.h"
#include <bits/stdc++.h>
#define ull unsigned long long
using namespace std;
void init(int c, int t) {
    ;
}
mt19937 rnd(random_device{}());
// mt19937 rnd(0);
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    vector<int> deg(n, 0);
    for(int i = 0; i < m; i++) {
        u[i]--, v[i]--;
        deg[u[i]]++, deg[v[i]]++;
    }
    int ans1, ans2, ans;
    if(~k & 1) {
        ans1 = n * (n - 1) / 2;
        if((k * (k - 1) / 2) & 1) {
            ans2 = n * (n - 1) / 2;
        }
        else {
            ans2 = n * (n - 1) / 2;
            if((n * (n - 1) / 2 - m) & 1) ans2--;
        }
        ans = ans2;
    }
    else if((k * (k - 1) / 2) & 1) {
        ans1 = n * (n - 1) / 2;
        int ct = 0;
        for(int i = 0; i < n; i++) if((deg[i] ^ n ^ 1) & 1) ct++;
        ans1 -= ct >> 1;
        ans = ans1;
    }
    else  {
        ans1 = n * (n - 1) / 2;
        int ct = 0;
        for(int i = 0; i < n; i++) if((deg[i] ^ n ^ 1) & 1) ct++;
        ans1 -= ct >> 1;
        if((ans1 ^ m) & 1) {
            ans1--;
            if(n * (n - 1) / 2 - ans1 == 1) ans1 -= 2;
        }
        ans = ans1;
    }
    report(ans);
    auto solver1 = [&]() {
        auto gethsh = [&](const vector<ull> &x) {
            ull res = 0;
            int ct = 0;
            for(int i = 0; i < n; i++) for(int j = i + 1; j < n; j++) {
                if(x[i] >> j & 1) res |= 1ull << ct; ct++;
            }
            return res;
        };
        vector<ull> bs(n, 0);
        for(int i = 0; i < m; i++) bs[u[i]] |= 1ull << v[i], bs[v[i]] |= 1ull << u[i];
        auto count = [&](vector<ull> &bs) {
            int s = 0;
            for(int i = 0; i < n; i++) s += __builtin_popcountll(bs[i]);
            s >>= 1;
            return s;
        };
        vector<int> perm(n);
        for(int i = 0; i < n; i++) perm[i] = i;
        unordered_map<ull, int> mp;
        vector<tuple<vector<ull>, int, int> > cc;
        int idx = 1; cc.emplace_back(bs, -1, 0), mp[gethsh(bs)] = 0;
        priority_queue<pair<int, int> > pq;
        pq.emplace(count(bs), 0);
        while(!pq.empty()) {
            auto [_, x] = pq.top(); pq.pop();
            auto [bs, lst, dis] = cc[x];
            // cerr << _ << ' ' << x << '\n';
            if(_ == ans) {
                vector<vector<int> > ret;
                while(x) {
                    int y = get<1>(cc[x]);
                    // cerr << x << ' ' << y << '\n';
                    vector<int> nw;
                    for(int i = 0; i < n; i++) if(get<0>(cc[x])[i] != get<0>(cc[y])[i]) {
                        nw.emplace_back(i + 1);
                    }
                    // cerr << nw.size() << '\n';
                    // assert(nw.size() == k);
                    ret.emplace_back(nw);
                    x = y;
                }
                reverse(ret.begin(), ret.end());
                for(auto v : ret) invert(v);
                return ;
            }
            if(dis == p) continue ;
            for(int T = 5; T; T--) {
                shuffle(perm.begin(), perm.end(), rnd);
                ull nd = 0;
                for(int i = 0; i < k; i++) nd |= 1ull << perm[i];
                auto nw = bs;
                for(int i = 0; i < k; i++) nw[perm[i]] ^= (1ull << perm[i]) ^ nd;
                ull hsh = gethsh(nw);
                if(mp.find(hsh) != mp.end()) {
                    int y = mp[hsh];
                    if(get<2>(cc[y]) > dis + 1) {
                        get<1>(cc[y]) = x, get<2>(cc[y]) = dis + 1;
                    }
                }
                else if(idx <= 200000){
                    // cerr << "new = " << idx << " : \n";
                    // for(int i = 0; i < n; i++, cerr << '\n') for(int j = 0; j < n; j++) cerr << (nw[i] >> j & 1) << ' ';
                    mp[hsh] = idx++, cc.emplace_back(nw, x, dis + 1), pq.emplace(count(nw), idx - 1);
                }
            }
        }
        return ;
    };
    // if(n <= 8) {solver1(); return ;}
    auto solver2 = [&]() {
        vector<vector<int> > mat(n, vector<int> (n, 0));
        for(int i = 0; i < m; i++) mat[u[i]][v[i]] = mat[v[i]][u[i]] = 1;
        vector<int> ok(n, 0);
        for(int i = 0; i < n; i++) {
            ok[i] = (deg[i] ^ n ^ 1) & 1;
            // cerr << "ok " << i << ' ' << ok[i] << '\n';
        }
        int X = 0, Y = -1;
        for(int i = 1; i < n; i++) if(ok[i] == ok[0]) {
            Y = i; break ;
        }
        if(Y == -1) {
            X = 1;
            for(int i = 2; i < n; i++) if(ok[i] == ok[1]) {Y = i; break ;}
        }
        assert(~Y);
        vector<tuple<int, int, int> > upd;
        // cerr << "X Y " << X << ' ' << Y << '\n';
        auto op = [&](int a, int b, int c) {
            // cerr << a << ' ' << b << ' ' << c << '\n';
            // assert(a != b && b != c && c != a);
            // assert(0 <= a && a < n);
            // assert(0 <= b && b < n);
            // assert(0 <= c && c < n);
            upd.emplace_back(a, b, c);
            mat[a][b] ^= 1, mat[a][c] ^= 1, mat[b][c] ^= 1, mat[b][a] ^= 1, mat[c][a] ^= 1, mat[c][b] ^= 1;
        };
        for(int i = 0; i < n; i++) if(i != X && i != Y) {
            for(int j = i + 1; j < n; j++) if(j != X && j != Y && !mat[i][j]) {
                op(X, i, j);
            }
        }
        vector<int> par;
        for(int i = 0; i < n; i++) if(i != X && i != Y) {
            if(mat[i][X] && mat[i][Y]) continue ;
            if(!mat[i][X] && !mat[i][Y]) {
                op(X, Y, i);
                continue ;
            }
            else par.emplace_back(i);
        }
        auto print_all_edges = [&]() {
            for(int i = 0; i < n; i++, cerr << '\n') {
                for(int j = 0; j < n; j++) {
                    cerr << mat[i][j] << ' ';
                }
            }    
        };
        int siz = par.size();
        // cerr << siz << '\n';
        for(int i = 0, x, y; i + 1 < siz; i += 2) {
            x = par[i], y = par[i + 1];
            // cerr << "adjust " << x << ' ' << y << '\n';
            if(mat[Y][x] && mat[Y][y]) swap(X, Y);
            if(mat[X][x] && mat[X][y]) {
                op(Y, x, y);
            }
            else {
                if(mat[X][y] && mat[Y][x]) swap(x, y);
                // cerr << "test " << X << ' ' << x << ' ' << Y << ' ' << y << '\n';
                if(mat[X][x] && mat[Y][y]) {
                    op(X, x, y), op(X, x, Y);
                }
                else assert(false);
            }
            // print_all_edges();
        }
        if((siz & 1) && !mat[X][Y]) {
            op(X, Y, par.back());
        }
        if(upd.size() > p) return ;
        for(auto v : upd) {
            auto [a, b, c] = v;
            vector<int> vc = {a + 1, b + 1, c + 1};
            invert(vc);
        }
        // for(int i = 0; i < n; i++, cerr << '\n') {
        //     for(int j = 0; j < n; j++) cerr << mat[i][j] << ' ';
        // }
    };
    if(k == 3) {
        solver2();
        return ;
    }
    return ;
}