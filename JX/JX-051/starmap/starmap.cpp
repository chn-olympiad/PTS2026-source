#include <bits/stdc++.h>
#include "starmap.h"

#define pi pair<int,int>
#define fi first
#define se second

// #define db long double
#define db double
#define i128 __int128

using namespace std;

void init(int c,int t){
    return;
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    // report(6);
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
    mt19937 rng(13163);
    vector<int> t;
    vector<vector<int>> opt,op,f,g;
    for(int i(0);i<=n;++i){
        vector<int> tmp;
        for(int j(0);j<=n;++j){
            tmp.push_back(0);
        }
        f.push_back(tmp);
    }
    int ans=m,now=m;
    for(int i(1);i<=n;++i){
        t.push_back(i);
    }
    for(int i(0);i<m;++i){
        f[u[i]][v[i]]=f[v[i]][u[i]]=1;
    }
    int tim=1000;
    while(tim--){
        op.clear();
        g=f;
        now=m;
        for(int tt(0);tt<p;++tt){
            shuffle(t.begin(),t.end(),rng);
            vector<int> tmp;
            for(int i(0);i<k;++i){
                tmp.push_back(t[i]);
            }
            for(int i(0);i<k;++i){
                for(int j(i+1);j<k;++j){
                    now-=g[tmp[i]][tmp[j]];
                    g[tmp[i]][tmp[j]]^=1;
                    g[tmp[j]][tmp[i]]^=1;
                    now+=g[tmp[i]][tmp[j]];
                }
            }
            op.push_back(tmp);
            if(now>ans){
                ans=now;
                opt=op;
            }
        }
    }
    report(ans);
    for(auto x:opt){
        invert(x);
    }
    return;
}
