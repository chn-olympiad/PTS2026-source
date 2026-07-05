#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int T){

}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
    vector<vector<int>> g(n+1);
    vector<int> deg(n+1, 0);
    for(auto &i : g)i.resize(n+1, 0);
    for(int i = 0; i < m; i++){
        g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
        deg[u[i]]++, deg[v[i]]++;
    }
    if(k == 3){
        vector<int> ok, boom;
        vector<int> to(n+1);
        for(int i = 1; i <= n; i++){
            if(n-1-deg[i]&1){
                boom.emplace_back(i);
            }else{
                ok.emplace_back(i);
            }
        }
        report(n*(n-1)/2-boom.size()/2);
        vector<vector<int>> res;
        for(int i = 0; i+1 < boom.size(); i += 2){
            to[boom[i]] = boom[i+1];
            to[boom[i+1]] = boom[i];
        }
        for(int i = 1; i <= n-2; i++){
            vector<int> no;
            for(int j = i+1; j <= n; j++){
                if(!g[i][j] && to[i] != j)no.emplace_back(j);
                if(g[i][j] && to[i] == j)no.emplace_back(j);
            }
            // assert(no.size()&1^1);
            for(int j = 0; j+1 < no.size(); j += 2){
                int x = i, y = no[j], z = no[j+1];
                res.emplace_back(vector<int>{x,y,z});
                g[x][y] ^= 1, g[y][x] ^= 1;
                g[x][z] ^= 1, g[z][x] ^= 1;
                g[y][z] ^= 1, g[z][y] ^= 1;
            }
        }
        for(auto i : res)invert(i);
        return;
    }
    if(k&1^1){
        int ans = n*(n-1)/2;
        if(k*(k-1)/2&1^1 && n*(n-1)/2-m&1)ans--;
        report(ans);
    }else{
        vector<int> ok, boom;
        vector<int> to(n+1);
        for(int i = 1; i <= n; i++){
            if(n-1-deg[i]&1){
                boom.emplace_back(i);
            }else{
                ok.emplace_back(i);
            }
        }
        for(int i = 0; i+1 < boom.size(); i += 2){
            to[boom[i]] = boom[i+1];
            to[boom[i+1]] = boom[i];
        }
        int sum = 0;
        for(int i = 1; i <= n-2; i++){
            vector<int> no;
            for(int j = i+1; j <= n; j++){
                if(!g[i][j] && to[i] != j)no.emplace_back(j);
                if(g[i][j] && to[i] == j)no.emplace_back(j);
            }
            // assert(no.size()&1^1);
            for(int j = 0; j+1 < no.size(); j += 2){
                int x = i, y = no[j], z = no[j+1];
                sum ++;
                g[x][y] ^= 1, g[y][x] ^= 1;
                g[x][z] ^= 1, g[z][x] ^= 1;
                g[y][z] ^= 1, g[z][y] ^= 1;
            }
        }
        int ans = 0;
        for(int i = 1; i <= n; i++){
            for(int j = i+1; j <= n; j++){
                if(g[i][j])ans++;
            }
        }
        // cerr << sum << " " << boom.size() << " " << ans << " " << k << "!!";
        if(sum & 1){
            if(boom.size())ans--;
            else ans -= 3;
        }
        report(ans);
    }
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static