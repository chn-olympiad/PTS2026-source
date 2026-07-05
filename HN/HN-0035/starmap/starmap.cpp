#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int kmaxn=510,kmaxP=2e5+10;
void init(int c, int t){
    return;
}
bitset<kmaxn>e[kmaxn];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=1;i<=n;i++){
        e[i].reset();
    }
    for(int i=0;i<m;i++){
        e[u[i]][v[i]]=1;
        e[v[i]][u[i]]=1;
    }
    if(k==2){
        vector<pair<int,int> >R;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(!e[i][j]){
                    R.push_back({i,j});
                }
            }
        }
        report(n*(n-1)/2);
        for(pair<int,int>i:R){
            vector<int>D;
            D.push_back(i.first),D.push_back(i.second);
            invert(D);
        }
        return ;
    }
    if(k>=3){
        vector<vector<int> >An;
        int ans=0;
        for(int i=2;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                ans++;
                if(!e[i][j]){
                    vector<int>D;
                    D.push_back(i);
                    D.push_back(j);
                    D.push_back(1);
                    e[1][i]=e[1][i]^1;
                    e[1][j]=e[1][j]^1;
                    An.push_back(D);
                }
            }
        }
        int ba=0;
        for(int i=2;i<=n;i++){
            if(e[1][i]){
                ans++;
            }else{
                if(ba){
                    ans++;
                    vector<int>D;
                    D.push_back(1);
                    D.push_back(i);
                    D.push_back(ba);
                    An.push_back(D);
                    ba=0;
                }else{
                    ba=i;
                }
            }
        }
        report(ans);
        if(k>3)return ;
        for(vector<int>I:An){
            invert(I);
        }
        return ;
    }
    return ;
}
/*
每个答案都非常接近最大值。
我猜答案期望是Max-k/4
*/