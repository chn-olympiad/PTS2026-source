#include <iostream>
#include <cstdio>
#include <vector>
#include "starmap.h"
using namespace std;
void init(int c,int t){
    return;
}
bool G[510][510];
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    for(int u_=1;u_<=n;u_++){
        for(int v_=u_+1;v_<=n;v_++){
            G[u_][v_]=false;
        }
    }
    for(int i=0;i<m;i++){
        G[u[i]][v[i]]=true;
    }
    if(k==2){
        report(n*(n-1)/2);
        for(int u_=1;u_<=n;u_++){
            for(int v_=u_+1;v_<=n;v_++){
                if(G[u_][v_]==false){
                    vector<int> pre;
                    pre.push_back(u_);
                    pre.push_back(v_);
                    invert(pre);
                }
            }
        }
    }
    else{
        vector<vector<int> > vec;
        for(int u_=2;u_<=n;u_++){
            for(int v_=u_+1;v_<=n;v_++){
                if(G[u_][v_]==false){
                    vector<int> pre;
                    pre.push_back(1);
                    pre.push_back(u_);
                    pre.push_back(v_);
                    vec.push_back(pre);
                    G[u_][v_]=true;
                    G[1][u_]=!G[1][u_];
                    G[1][v_]=!G[1][v_];
                }
            }
        }
        vector<int> need_change;
        for(int u_=2;u_<=n;u_++){
            if(G[1][u_]==false){
                need_change.push_back(u_);
            }
        }
        for(int i=1;i<need_change.size();i+=2){
            int u_=need_change[i-1],v_=need_change[i];
            vector<int> pre;
            pre.push_back(1);
            pre.push_back(u_);
            pre.push_back(v_);
            vec.push_back(pre);
            G[u_][v_]=false;
            G[1][u_]=true;
            G[1][v_]=true;
        }
        int ans=0;
        for(int u_=1;u_<=n;u_++){
            for(int v_=u_+1;v_<=n;v_++){
                if(G[u_][v_]){
                    ans++;
                }
            }
        }
        report(ans);
        for(int i=0;i<vec.size();i++){
            invert(vec[i]);
        }
    }
}
