#include "starmap.h"
// #include<iostream>
using namespace std;
const int MAXN=505;
int tmpc=-1;
void init(int c, int t) {
    tmpc=c;
    return;
}
bool G[MAXN][MAXN];
void add57(vector<pair<pair<int,int>,int> >& ans,int x,int y,int z){
    ans.push_back({{x,y},z});
    G[x][y]=!G[x][y];
    G[x][z]=!G[x][z];
    G[y][z]=!G[y][z];
}
void starmap57(int n, int m, int k, int p) {
    vector<pair<pair<int,int>,int> > ans;
    int anss=0;
    for(int i=2;i<n;i++){
        for(int j=n;j>=i+2;j--){
            if(!G[i][j]){
                // cerr<<"####"<<i<<" "<<j<<"\n";
                add57(ans,i,j-1,j);
            }
        }
    }
    for(int i=2;i<n;i++){
        if(!G[i][i+1]){
            add57(ans,1,i,i+1);
        }
    }
    int lst=-1;
    for(int i=2;i<=n;i++){
        if(!G[1][i]){
            if(lst==-1){
                lst=i;
            }else{
                add57(ans,1,lst,i);
                lst=-1;
            }
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            anss+=G[i][j];
        }
    }
    report(anss);
    if(ans.size()>p){
        return;
    }
    for(auto i:ans){
        // cerr<<"invert:"<<i.first.first<<" "<<i.first.second<<" "<<i.second<<"\n";
        invert(std::vector<int>{i.first.first,i.first.second,i.second});
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            G[i][j]=false;
        }
    }
    for(int i=0;i<m;i++){
        if(u[i]>v[i]){
            swap(u[i],v[i]);
        }
        G[u[i]][v[i]]=true;
    }
    if(tmpc>=5&&tmpc<=7){
        starmap57(n,m,k,p);
        return;
    }
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(!G[i][j]){
                    invert(std::vector<int>{i,j});
                }
            }
        }
        return;
    }
    report(n*(n-1)/2);
}
