#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void report(int c);
void invert(std::vector<int> s);
void init(int c, int t){
    ;
}
const int N=505;
int mp[N][N];
int rd[N];
int sta[N*N],tot;
int sn;
int bg;
void findroad(int x){
    // printf("nwis %d\n",x);
    for(int y=1;y<=sn;y++){
        if(x==y||mp[x][y]) continue;
        mp[x][y]=mp[y][x]=1;
        sta[++tot]=y;
        if(y==bg) return;
        findroad(y);
        break;
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            mp[i][j]=0;
        }
    }
    sn=n;
    for(int i=0;i<m;i++){
        mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
    }
    vector<int> vec;
    for(int i=1;i<=n;i++){
        rd[i]=-1;
        for(int j=1;j<=n;j++) rd[i]+=(mp[i][j]==0);
        if(rd[i]&1) vec.push_back(i);
    }
    report(n*(n-1)/2-(vec.size()/2));
    if(k!=3){
        return;
    }
    for(int i=0;i<vec.size();i+=2){
        int nu=vec[i],nv=vec[i+1];
        mp[nu][nv]^=1;mp[nv][nu]^=1;
    }
    for(int i=1;i<=n;i++){
        sta[tot=1]=i;
        bg=i;
        findroad(i);
        // printf("findroad %d\n",tot);
        // for(int j=1;j<=tot;j++) printf("%d ",sta[j]);puts("");
        if(tot<=2) continue;
        for(int j=2;j+1<tot;j++){
            vector<int> nw;
            nw.push_back(sta[1]);
            nw.push_back(sta[j]);
            nw.push_back(sta[j+1]);
            invert(nw);
        }
        i--;
    }
}