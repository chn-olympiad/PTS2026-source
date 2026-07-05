#include "starmap.h"
#include<bits/stdc++.h>

using namespace std;

mt19937_64 mrd(20260308);

void init(int c, int t) {
    return;
}

const int N = 509, L = 500009;
bool bb[N][N];
int cnt;
vector<int> ff[L];

int n, k;

int F(){
    int cc = 0;
    for(int i = 1; i <= n; i++){
        for(int j = i+1; j <= n; j++){
            cc += bb[i][j];
        }
    }
    return cc;
}

vector<vector<int> > zans;

vector<int> tt;

void dfs(int x, int y){
    if(x == k){
        ff[cnt++] = tt;
        // assert(tt.size() == k);
        return ;
    }
    for(int i = y+1; i <= n; i++){
        tt.push_back(i);
        dfs(x+1, i);
        tt.pop_back();
    }
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    ::n = n;
    ::k = k;
    cnt = 0;
    memset(bb, 0, sizeof(bb));
    for(int i = 0; i < m; i++){
        if(u[i] > v[i]) swap(u[i], v[i]);
        bb[u[i]][v[i]] = 1;
    }
    tt.clear();
    dfs(0, 0);
    // cerr<<"cnt: "<<cnt<<endl;
    int aans = -1;
    vector<vector<int> > zzans;
    // cerr<<ans<<endl;
    for(int o = ((n<=8)?1000:50); o; o--){
        int ans = F();
        zans.clear();
        shuffle(ff, ff+cnt, mrd);
        while(1){
            int pi = 0, maxx = 0;
            for(int i = 0; i < cnt; i++){
                int del = 0;
                for(int j = 0; j < k; j++){
                    for(int l = j+1; l < k; l++){
                        if(bb[ff[i][j]][ff[i][l]]){
                            del--;
                        }else{
                            del++;
                        }
                    }
                }
                if(del > maxx){
                    maxx = del;
                    pi = i;
                }
            }
            if(pi == 0){
                break;
            }else{
                ans += maxx;
                for(int j = 0; j < k; j++){
                    for(int l = j+1; l < k; l++){
                        bb[ff[pi][j]][ff[pi][l]] ^= 1;
                    }
                }
                zans.push_back(ff[pi]);
            }
        }
        for(vector<int> i : zans){
            for(int j = 0; j < k; j++){
                for(int l = j+1; l < k; l++){
                    bb[i[j]][i[l]] ^= 1;
                }
            }
        }
        if(ans > aans){
            aans = ans;
            zzans = zans;
            // cerr<<"aans: "<<aans<<endl;
        }
    }

    report(aans);
    if(zzans.size() <= p){
        for(vector<int> i : zzans){
            invert(i);
        }
    }
}