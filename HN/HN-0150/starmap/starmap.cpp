#include<bits/stdc++.h>
#include "starmap.h"
const int N=505;
bool vis[N][N];
struct Node{
    int a,b,c;
};
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    std::vector<Node> re;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            vis[i][j]=0;
        }
    }
    for(int i=0;i<m;i++){
        vis[u[i]][v[i]]=1;
    }
    for(int i=3;i<=n;i++){
        for(int j=1;j<i-1;j++){
            if(vis[j][i-1]==0){
                re.push_back((Node){i,j,i-1});
                vis[i][j]=!vis[i][j];
                vis[i][i-1]=!vis[i][i-1];
                vis[j][i-1]=!vis[j][i-1];
            }
        }
    }
    int s=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            s+=vis[i][j];
        }
    }
    report(s);
    for(int i=0;i<re.size();i++){
        std::vector<int> tmp;
        tmp.push_back(re[i].a);
        tmp.push_back(re[i].b);
        tmp.push_back(re[i].c);
        invert(tmp);
    }
}
