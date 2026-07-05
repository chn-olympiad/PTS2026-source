#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
#define pii pair<ll, ll>
#define ALL(v) (v).begin(), (v).end()
#define rep(i, a, b) for(ll i = (a); i <= (b); ++i)
#define per(i, a, b) for(ll i = (a); i >= (b); --i)
template <class T>
using Ve = vector<T>;
int typ, n, deg[1009], id[509][509], tot;
bitset<509> e[509], bs[509], E, ch, res;
Ve<int> vc[509];
void init(int c, int t) {
    typ = c;
    return;
}
mt19937 rnd(108432);
bool flag;
void starmap(int _n, int m, int k, int p, Ve<int> u, Ve<int> v) {
    n = _n; flag = 0;
    rep(i, 0, n + 1) deg[i] = 0;
    rep(i, 0, m - 1) deg[u[i]]++, deg[v[i]]++;
    int sum = 0, t = k * (k - 1) / 2;
    tot = 0;
    rep(i, 1, n) {
        rep(j, i + 1, n) id[i][j] = tot, ++tot;
    }
    // cout << n * (n - 1) / 2 << " " << k * (k - 1) / 2 << endl;
    if(k & 1) {
        rep(i, 1, n) {
            if((deg[i] & 1) != ((n - 1) & 1)) sum += n - 2;
            else sum += n - 1;
        }
        sum >>= 1;
        if(!(t & 1) && (m & 1) != (sum & 1)) {
            if(sum == n * (n - 1) / 2) sum -= 3;
            else --sum;
        }
    }
    else {
        sum = n * (n - 1) / 2;
        if(!(t & 1) && (m & 1) != (sum & 1)) --sum;
    }
    report(sum);
    if(5 <= typ && typ <= 7) {
        bitset<250009> E, res;
        E.reset();
        rep(i, 0, m - 1) {
            if(u[i] > v[i]) swap(u[i], v[i]);
            E.set(id[u[i]][v[i]]);
        }
        ll over = n * (n - 1) / 2 - sum;
        res.reset();
        rep(i, 0, tot - 1) res.set(i);
        // cout << over << endl;
        if(k & 1) {
            Ve<ll> bad;
            rep(i, 1, n) {
                if((deg[i] & 1) != ((n - 1) & 1)) bad.pb(i);
            }
            // assert(bad.size() % 2 == 0);
            for(ll i = 0; i < (ll)bad.size(); i += 2) res[id[bad[i]][bad[i + 1]]] = 0, --over;
        }
        while(over) {
            rep(i, 1, n) {
                rep(j, i + 1, n) {
                    if(!over) break;
                    if(res[id[i][j]]) res[id[i][j]] = 0, --over;
                }
            }
        }
        Ve<Ve<int> > vec;
        rep(i, 1, n) {
            rep(j, i + 1, n) {
                if(res[id[i][j]] != E[id[i][j]]) {
                    ll k = j + 1;
                    E[id[i][j]] = !E[id[i][j]];
                    E[id[i][k]] = !E[id[i][k]];
                    E[id[j][k]] = !E[id[j][k]];
                    Ve<int> v; v.pb(i), v.pb(j), v.pb(k);
                    vec.pb(v);
                }
            }
        }
        for(auto v : vec) invert(v);
        return ;
    }
    if(n > 18) return ;
    rep(i, 0, n + 1) e[i].reset();
    rep(i, 0, m - 1) e[u[i] - 1][v[i] - 1] = e[v[i] - 1][u[i] - 1] = 1;
    if(k == 2) {
        rep(i, 0, n - 1) {
            rep(j, i + 1, n - 1) {
                if(!e[i][j]) {
                    Ve<int> tmp = {(int)i + 1, (int)j + 1};
                    invert(tmp);
                }
            }
        }
        return ;
    }
    rep(i, 0, tot + 1) bs[i].reset(), vc[i].clear();
    ll C = 0;
    rep(S, 0, (1 << n) - 1) {
        if(__builtin_popcount(S) != k) continue;
        bitset<509> b;
        rep(i, 0, n - 1) {
            if(!((S >> i) & 1)) continue;
            rep(j, i + 1, n - 1) {
                if(!((S >> j) & 1)) continue;
                b.set(id[i + 1][j + 1]);
            }
        }
        Ve<int> vec = {(int)S};
        per(i, tot - 1, 0) {
            if(!b[i]) continue;
            if(!bs[i].count()) {
                bs[i] = b;
                vc[i] = vec;
                ++C;
                break;
            }
            b ^= bs[i];
            for(int x : vc[i]) {
                auto it = find(ALL(vec), x);
                if(it != vec.end()) vec.erase(it);
                else vec.pb(x);
            }
        }
    }
    E.reset(), ch.reset();
    rep(i, 0, m - 1) {
        if(u[i] > v[i]) swap(u[i], v[i]);
        E.set(id[u[i]][v[i]]);
    }
    ll over = n * (n - 1) / 2 - sum;
    res.reset();
    rep(i, 0, tot - 1) res.set(i);
    // cout << over << endl;
    if(k & 1) {
        Ve<ll> bad;
        rep(i, 1, n) {
            if((deg[i] & 1) != ((n - 1) & 1)) bad.pb(i);
        }
        // assert(bad.size() % 2 == 0);
        for(ll i = 0; i < (ll)bad.size(); i += 2) res[id[bad[i]][bad[i + 1]]] = 0, --over;
    }
    while(over) {
        rep(i, 1, n) {
            rep(j, i + 1, n) {
                if(!over) break;
                if(res[id[i][j]]) res[id[i][j]] = 0, --over;
            }
        }
    }
    Ve<int> vec;
    per(i, tot - 1, 0) {
        if(E[i] != res[i]) {
            for(int x : vc[i]) {
                auto it = find(ALL(vec), x);
                if(it != vec.end()) vec.erase(it);
                else vec.pb(x);
            }
            E ^= bs[i];
        }
    }
    for(int S : vec) {
        Ve<int> v;
        rep(i, 0, n - 1) {
            if((S >> i) & 1) v.pb(i + 1);
        }
        invert(v);
    }
}


/*
g++ -std=c++14 -O2 -Wall -Wextra grader.cpp -o grader && ./grader
*/