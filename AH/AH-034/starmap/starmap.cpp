#include "starmap.h"
#include<cstdio>
#include<iostream>
#include<ctime>
#include<cstdlib>
#include<cstring>
#define CPS CLOCKS_PER_SEC
#define N 505
using namespace std;
double cl1,cl2;
bool fl;
void init(int c, int t) {
    if(c<=7&&c>=5) fl=true;
    return;
}
int b[N];
int mark[N][N],mcur;
int maxn,c1,deg[N];
vector<int> g[20005],ans[20005];
void rand(int n,int k,int l){
    g[l].clear();
    for(int i=1;i<=n;i++) b[i]=0;
    for(int i=1;i<=k;i++){
        int a=rand()%(n-i+1)+1;
        int j=1;
        while(a){
            while(b[j]) j++;
            a--,j++;
        }
        g[l].push_back(--j);
        b[j]=1;
    }
    return ;
}
void func(int l){
    for(auto u:g[l]){
        for(auto v:g[l]){
            if(u<=v) continue;
            if(mark[u][v]) mark[u][v]=mark[v][u]=0,mcur--;
            else mark[u][v]=mark[v][u]=1,mcur++;
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    srand(time(0));
    cl1=clock();
    for(int i=1;i<=5000;i++) ans[i].clear();
    for(int i=1;i<=n;i++) deg[i]=0;
    maxn=mcur=m;
    int cnt=0;
    memset(mark,0,sizeof(mark));
    for(int i=0;i<m;i++){
        mark[u[i]][v[i]]=mark[v[i]][u[i]]=1;
        deg[u[i]]++,deg[v[i]]++;
    }
    if(fl){
        int aa=n*(n-1);
        for(int i=1;i<=n;i++){
            if((n-1-deg[i])%2!=0) deg[i]=-1,aa--;
        }
        maxn=aa/2;
        report(maxn);
        for(int i=1;i<=n-2;i++){
            for(int j=i+1;j<n;j++){
                if(mark[i][j]==0){
                    if(deg[i]==deg[j]&&deg[i]==-1){
                        deg[i]=deg[j]=0;
                        continue;
                    }
                    invert(vector<int> {i,j,j+1});
                    mark[i][j]=mark[j][i]=!mark[i][j];
                    mark[i][j+1]=mark[j+1][i]=!mark[i][j+1];
                    mark[j][j+1]=mark[j+1][j]=!mark[j][j+1];
                }else if(deg[i]==deg[j]&&deg[j]==-1){
                    invert(vector<int> {i,j,j+1});
                    mark[i][j]=mark[j][i]=!mark[i][j];
                    mark[i][j+1]=mark[j+1][i]=!mark[i][j+1];
                    mark[j][j+1]=mark[j+1][j]=!mark[j][j+1];
                    deg[i]=deg[j]=0;
                }
            }
        }
        return ;
    }
    while(cl2-cl1<=0.5*CPS&&cnt<=20000){
        cnt++;
        rand(n,k,cnt);
        func(cnt);
        if(mcur>maxn){
            maxn=mcur,c1=cnt;
            for(int i=1;i<=cnt;i++) ans[i]=g[i];
        }
        cl2=clock();
    }
    report(maxn);
    for(int i=1;i<=min(c1,p);i++){
        invert(ans[i]);
    }
}
