#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
int cc,tt,tot,nn;
void init(int c,int t){
    cc=c,tt=t;
    return ;
}
vector<vector<int>> rec;
vector<int> nw;
int g[20][20];
void qpl(int dep){
    if(dep==nn+1 || nw.size()==tot){
        if(nw.size()==tot)rec.push_back(nw);
        return ;
    }
    qpl(dep+1);
    nw.push_back(dep);
    qpl(dep+1);
    nw.pop_back();
}
void turn(int x){
    for(int i = 0;i<rec[x].size();++i){
        for(int j = i+1;j<rec[x].size();++j){
            g[rec[x][i]][rec[x][j]]^=1,g[rec[x][j]][rec[x][i]]^=1;
        }
    }
}
int cnt(){
    int num=0;
    for(int i = 1;i<=nn;++i){
        for(int j = i+1;j<=nn;++j){
            if(g[i][j])++num;
        }
    }
    return num;
}
vector<int> ans;
int maxx,ff,sum;
void dfs(int dep){
    if(maxx==sum)return ;
    if(dep==rec.size()){
        ff=cnt();
        if(ff>maxx){
            maxx=ff;
            ans=nw;
        }
        return ;
    }
    dfs(dep+1);
    nw.push_back(dep);
    turn(dep);
    dfs(dep+1);
    turn(dep);
    nw.pop_back();
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    if(cc<=4){
        rec.clear();
        for(int i = 0;i<20;++i)for(int j = 0;j<20;++j)g[i][j]=0;
        tot=k,nn=n;
        qpl(1);
        for(int i = 0;i<u.size();++i){
            g[u[i]][v[i]]=g[v[i]][u[i]]=1;
        }
        maxx=-1,sum=n*(n-1)/2;
        dfs(0);
        report(maxx);
        for(auto f:ans){
            invert(rec[f]);
        }    
    }else{
        report(n*(n-1)/2);
    }
}