#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505;
int g[N][N];
struct node{
    int a,b,c;
};vector<node> cz;
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    cz.clear();
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)g[i][j]=0;
    for(int i=0;i<m;i++){
        g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    }
    for(int i=1;i+1<=n;i+=2){
        for(int j=i+2;j<=n;j++){
            if(g[i][j]==0&&g[i+1][j]==0){
                g[i][j]=g[i+1][j]=1,g[i][i+1]^=1;
                cz.push_back({i,i+1,j});
                p--;
            }
            if(p==0)break;
        }
        if(p==0)break;
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(g[i][j])ans++;
        }
    }
    report(ans);
    for(node tmp:cz){
        invert(vector<int>{tmp.a,tmp.b,tmp.c});
    }
}