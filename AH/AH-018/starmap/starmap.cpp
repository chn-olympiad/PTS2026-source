#include "starmap.h"
#include <bits/stdc++.h>
//#define filename "starmap"
#define upw(i, a, b) for(int i = (a); i <= (b); ++i)
#define dnw(i, a, b) for(int i = (a); i >= (b); --i)
using namespace std;

#define inf 0x3f3f3f3f
#define Linf 0x3f3f3f3f3f3f3f3fll
#define pii pair<int, int>
#define all(v) v.begin(), v.end()

template<class T> bool vmin(T &a, T b) { return b < a ? (a = b, 1) : 0; }
template<class T> bool vmax(T &a, T b) { return b > a ? (a = b, 1) : 0; }
template<class T> void clear(T &a) { T().swap(a); }

const int N = 505;

int Type;

void init(int c, int t) {
    Type = c;
}

int n, m, k, p;
namespace sub1 {
    set<int> G[N];
    void main(vector<int> U, vector<int> V) {
        upw(i, 1, n) clear(G[i]);
        upw(i, 1, n) upw(j, 1, n) if(i != j) G[i].insert(j);
        upw(i, 0, m - 1) G[U[i]].erase(V[i]), G[V[i]].erase(U[i]);
        int ans = m;
        vector<vector<int> > res;
        upw(round, 1, p) {
            int u = -1;
            upw(i, 1, n) if(G[i].size() >= 2) {
                u = i;
                break;
            }
            if(u == -1) break;

            int x = *G[u].begin(); G[u].erase(G[u].begin());
            int y = *G[u].begin(); G[u].erase(G[u].begin());
            G[x].erase(u), G[y].erase(u);
            //cerr << u << ' ' << x << ' ' << y << '\n';
            ans += 2;
            res.push_back({u, x, y});
            if(G[x].count(y)) {
                ans ++;
                G[x].erase(y), G[y].erase(x);
            }
            else {
                ans --;
                G[x].insert(y), G[y].insert(x);
            }
        }
        //cerr << ans << '\n';
        report(ans);
        for(auto &vec : res) invert(vec);
    }
}

namespace sub2 {
    const int N = 20;
    int G[N];
    void main(vector<int> U, vector<int> V) {
        upw(i, 0, m - 1) {
            --U[i], --V[i];
            G[U[i]] |= 1 << V[i], G[V[i]] |= 1 << U[i];
        }
        vector<int> cand;
        upw(mask, 0, (1 << n) - 1) if(__builtin_popcount(mask) == k) {
            cand.push_back(mask);
        }

        int ans = m;
        vector<int> res;
        upw(round, 1, p) {
            int S = -1, d = 0;
            for(auto mask : cand) {
                int cnt = 0, tot = k * (k - 1);
                upw(i, 0, n - 1) if(mask & (1 << i)) {
                    int val = __builtin_popcount(G[i] & mask);
                    cnt += val, tot -= val;
                }
                if(tot > cnt) {
                    d = tot - cnt;
                    S = mask;
                    break;
                }
            }
            //upw(i, 0, n - 1) {
            //    upw(j, 0, n - 1) {
            //        cerr << (G[i] >> j & 1) << ' ';
            //    }
            //    cerr << '\n';
            //}
            //cerr << "meow? " << d << '\n';
            if(S == -1) break;
            ans += d >> 1;
            upw(i, 0, n - 1) if(S & (1 << i)) {
                G[i] ^= (S ^ (1 << i));
            }
            res.push_back(S);
        }
        //cerr << ans << '\n';
        report(ans);
        for(auto mask : res) {
            vector<int> vec;
            //cerr << " " << mask << ": ";
            upw(i, 0, n - 1) if(mask & (1 << i)) {
                vec.push_back(i + 1);
                //cerr << i << ' ';
            }
            //cerr << '\n';
            invert(vec);
        }
    }
}

void starmap(int n, int m, int k, int p, vector<int> U, vector<int> V) {
    ::n = n, ::m = m, ::k = k, ::p = p;
    if(Type >= 5 && Type <= 7) {
        return sub1::main(U, V);
    }
    if(Type <= 4) return sub2::main(U, V);
}

/*
void WaterM() {

}

signed main() {
    freopen(filename".in", "r", stdin), freopen(filename".out", "w", stdout);
    signed _ = 1;
    //scanf("%d", &Type);
    //scanf("%d", &_);
    upw(round, 1, _) {
        WaterM();
    }
    return 0;
}
*/
