#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long lld;
#define fup(i, bg, ed) for(int i = (bg); i <= (ed); i++)
#define fdn(i, bg, ed) for(int i = (bg); i >= (ed); i--)
#define mms(f, x) memset(f, x, sizeof f)

const int N = 510;
const int SZ = 5e4+10;
const int M = 30;
int cid, n, k;
int w[N][N], deg[N];
int id[N][N], pid;
// int allS[SZ], pS;
vector<vector<int>> ans;
// bitset<M> bs[M];
// bool vbs[M];

void init(int c, int t) {
    cid = c;
    return;
}
void sinvert(vector<int> p) {
    for(int i = 0; i < p.size(); i++)
        for(int j = 0; j < p.size(); j++)
            w[p[i]][p[j]] ^= 1;
    ans.emplace_back(p);
}
void build() {
    for(auto p : ans) invert(p);
}
vector<int> mdf;
bool flg;
void dfs(int cur, bitset<M> bs, int ans, int cans, int lst) {
    if(flg) return ;
    if(ans == bs.count()) {
        // cerr << cur << " " << cans << " " << bs.count() << "\n";
        // cerr << bs << "\n";
        for(int S : mdf) {
            vector<int> vec;
            fup(i, 1, n) if(S >> i & 1) vec.emplace_back(i);
            sinvert(vec);
        }
        flg = 1;
        // cerr << "Wow" << "\n";
        return ;
    }
    if(cans + (n - cur + 1) * (n - cur) / 2 < ans) return ;
    for(int S = lst; S < 1 << (n - cur); S++) if(__builtin_popcount(S) == k-1) {
        int T = (S << 1 | 1) << cur;
        // cerr << bitset<5>(T) << "\n";
        bitset<M> cs;
        fup(i, cur, n) if(T >> i & 1) fup(j, i+1, n) if(T >> j & 1) cs.set(id[i][j]);
        // cerr << cs << "\n";
        mdf.emplace_back(T);
        dfs(cur, bs ^ cs, ans, cans, S + 1);
        mdf.pop_back();
    }
    fup(j, cur+1, n) cans += (bool)bs[id[cur][j]];
    dfs(cur+1, bs, ans, cans, 0);
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    ::n = n;
    ::k = k;
    ans.clear();
    mms(w, 0); mms(deg, 0);
    for(int i = 0; i < m; i++) {
        if(u[i] > v[i]) swap(u[i], v[i]);
        w[u[i]][v[i]] = 1;
        deg[u[i]]++;
        deg[v[i]]++;
    }
    if(1 <= cid && cid <= 2) {
        int c = 0;
        // fup(i, 1, n) cerr << deg[i] << " \n"[i==n];
        if(k & 1) {
            fup(i, 1, n) if(((n - 1 - deg[i]) & 1)) c++;
        }
        assert((c&1)==0);
        int ans = n*(n-1)/2-c/2;
        if((k * (k - 1) / 2) % 2 == 0) {
            if((ans ^ m) & 1) {
                if((k & 1) && c == 0) ans -= 3;
                else --ans;
            }
        }
        report(ans);
        pid = flg = 0;
        fup(i, 1, n) fup(j, i+1, n) id[i][j] = ++pid;
        bitset<M> cur;
        fup(i, 1, n) fup(j, i+1, n) if(w[i][j]) cur.set(id[i][j]);
        dfs(1, cur, ans, 0, 0);
        cerr << flg << "\n";
        build();
        // for(int S = 0; S < 1 << n; S++) if(__builtin_popcount(S) == k) {
        //     allS[++pS] = S;
        // }
        // fup(i, 1, pS) {
        //     int S = allS[i];
        //     bitset<M> cur;
        //     fup(i, 1, n) if(S >> (i-1) & 1) fup(j, i+1, n) if(S >> (j-1) & 1) {
        //         cur.set(id[i][j]);
        //     }
        //     fdn(i, pid, 1) if(cur[i]) {
        //         if(!vbs[i]) {
        //             bs[i] = cur;
        //             vbs[i] = 1;
        //             break;
        //         }
        //         cur ^= bs[i];
        //     }
        // }
        // bitset<M> cur;
        // fup(i, 1, n) fup(j, i+1, n) if(w[i][j]) cur.set(id[i][j]);
        // fdn(i, pid, 1) if((cur ^ bs[i]).count() > cur.count()) cur ^= bs[i];
        // report(cur.count());
    }
    else if(5 <= cid && cid <= 7) {
        fup(i, 2, n) fup(j, i+1, n) if(!w[i][j]) {
            sinvert({ i, j, 1 });
        }
        vector<int> vec;
        fup(i, 2, n) if(!w[1][i]) {
            vec.emplace_back(i);
        }
        for(int i = 0; i + 1 < vec.size(); i += 2) {
            sinvert({ vec[i], vec[i+1], 1 });
        }
        int c = 0;
        fup(i, 1, n) fup(j, i+1, n) {
            c += w[i][j];
        }
        report(c);
        build();
    }else {
        int c = 0;
        // fup(i, 1, n) cerr << deg[i] << " \n"[i==n];
        if(k & 1) {
            fup(i, 1, n) if(((n - 1 - deg[i]) & 1)) c++;
        } else {
        }
        assert((c&1)==0);
        int ans = n*(n-1)/2-c/2;
        if((k * (k - 1) / 2) % 2 == 0) {
            if((ans ^ m) & 1) {
                if((k & 1) && c == 0) ans -= 3;
                else --ans;
            }
        }
        report(ans);

        // fup(i, 2, n) fup(j, i+1, n) if(!w[i][j]) {
        //     sinvert({ i, j, 1 });
        // }
        // vector<int> vec;
        // fup(i, 2, n) if(!w[1][i]) {
        //     vec.emplace_back(i);
        // }
        // for(int i = 0; i + 1 < vec.size(); i += 2) {
        //     sinvert({ vec[i], vec[i+1], 1 });
        // }
        // int c = 0;
        // fup(i, 1, n) fup(j, i+1, n) {
        //     c += w[i][j];
        // }
        // cerr << n * (n - 1) / 2 << " " << c << " " << vec.size() << "\n";
        // report(c);
        // build();
    }
}
