#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 510;
int ind[N], mat[N][N];
vector<int> fang;
vector<bitset<160> > bs;
void init(int c, int t) {
    srand(time(0));
    return;
}
int dfsc, ans, nn;
vector<int> pp, rr;
void dfs(bitset<160> nw, int dep){
    ++ dfsc;
    if(dep > 50 || dfsc > 100000){
        return;
    }
    if(nw.count() == nn * (nn - 1) / 2 || nw.count() > ans){
        ans = nw.count();
        rr = pp;
    }
    if(pp.size() > 0 && rand() % 10 == 0){
        nw ^= bs[pp.back()];
        pp.push_back(pp.back());
        dfs(nw, dep + 1);
        nw ^= bs[pp.back()];
        pp.pop_back();
        return;
    }
    for(int i = 0; i < fang.size(); ++ i){
        int p = rand() % fang.size();
        if((nw^bs[p]).count() > nw.count())
            if(rand()%50){pp.push_back(p);dfs(nw ^ bs[p], dep + 1);pp.pop_back();}
        else 
            if(rand()%50==0){pp.push_back(p);dfs(nw ^ bs[p], dep + 1);pp.pop_back();}
        
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    memset(ind, 0, sizeof(ind));
    memset(mat, 0, sizeof(mat));
    nn = n;
    for(int i = 0; i < m; ++ i){
        mat[u[i]][v[i]] = mat[v[i]][u[i]] = 1;
    }
    if(k == 3){
        int cnt = 0;
        for(int i = 0; i < m; ++ i){
            ++ ind[u[i]];
            ++ ind[v[i]];
            mat[u[i]][v[i]] = mat[v[i]][u[i]] = 1;
        }
        for(int i = 1; i <= n; ++ i){
            if((n - 1 - ind[i]) & 1){
                ++ cnt;
            }
        }
        report(n * (n - 1) / 2 - cnt / 2);
        int cc = 0;
        for(int i = 1; i <= n; ++ i){
            while(ind[i] != n - 1 && ind[i] != n - 2){
                int x = 0, y = 0;
                for(int j = i + 1; j <= n; ++ j){
                    if(!mat[i][j]){
                        if(y) continue;
                        if(x) y=j; else x=j;
                    }
                }
                for(int j = 1; j < i; ++ j){
                    if(!mat[i][j]){
                        if(y) continue;
                        if(x) y=j; else x=j;
                    }
                }
                ++ cc;
                // printf("%d %d %d %d %d\n", cc, i, x, y, ind[i]);
                invert(vector<int>{i, x, y});
                // assert(x != y && x > 0 && y > 0);
                ++ ind[i], ++ ind[x];
                ++ ind[i], ++ ind[y];
                if(mat[y][x]) -- ind[y], -- ind[x];
                else          ++ ind[y], ++ ind[x];
                mat[i][x] = mat[x][i] = mat[i][y] = mat[y][i] = 1;
                mat[x][y] ^= 1;
                mat[y][x] ^= 1;
            }
        }
    } else {
        fang.clear();
        for(int i = 0; i < (1 << n); ++ i){
            if(__builtin_popcount(i) == k){
                fang.push_back(i);
                int cc = 0;
                bitset<160> tmp;
                tmp.reset();
                for(int j = 1; j <= n; ++ j){
                    for(int k = j + 1; k <= n; ++ k){
                        if((i&(1<<j-1)) && (i&(1<<k-1))){
                            tmp[cc] = 1;
                        }
                        ++ cc;
                    }
                }
                bs.push_back(tmp);
            }
        }
        bitset<160> nw;
        int cc = 0;
        nw.reset();
        for(int j = 1; j <= n; ++ j){
            for(int k = j + 1; k <= n; ++ k){
                if(mat[j][k]){
                    nw[cc] = 1;
                }
                ++ cc;
            }
        }
        dfsc = ans = 0;
        dfs(nw, 0);
        report(ans);
        for(int i : rr){
            vector<int> j;
            j.clear();
            for(int p = 1; p <= n; ++ p){
                if(fang[i] & (1 << p - 1)){
                    j.push_back(p);
                }
            }
            // for(auto p : j) cerr << p << ' '; cerr << '\n';
            invert(j);
        }
    }
    // report(6);
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
}
